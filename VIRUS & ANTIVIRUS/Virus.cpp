#include <windows.h>
#include <shlobj.h>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

const char MANIFEST_NAME[] = "virus_manifest.txt";
const char COPY_SUFFIX[] = "_COPY";

struct ManifestEntry {
    string originalName;
    string copyName;
};

bool getDesktopPath(string& desktopPath) {
#ifdef DESKTOP_VIRUS_TEST_MODE
    char testPath[MAX_PATH];
    DWORD length = GetEnvironmentVariableA("DESKTOP_VIRUS_TEST_ROOT", testPath, MAX_PATH);
    if (length == 0 || length >= MAX_PATH) return false;
    desktopPath = testPath;
    return true;
#else
    char path[MAX_PATH];
    if (SHGetFolderPathA(NULL, CSIDL_DESKTOPDIRECTORY, NULL, SHGFP_TYPE_CURRENT, path) != S_OK)
        return false;
    desktopPath = path;
    return true;
#endif
}

string joinPath(const string& parent, const string& child) {
    if (!parent.empty() && (parent[parent.size() - 1] == '\\' || parent[parent.size() - 1] == '/'))
        return parent + child;
    return parent + "\\" + child;
}

bool equalsIgnoreCase(const string& first, const string& second) {
    if (first.size() != second.size()) return false;
    for (size_t i = 0; i < first.size(); ++i)
        if (tolower(static_cast<unsigned char>(first[i])) != tolower(static_cast<unsigned char>(second[i]))) return false;
    return true;
}

bool endsWithCopySuffix(const string& name) {
    if (name.size() < 5) return false;
    return equalsIgnoreCase(name.substr(name.size() - 5), COPY_SUFFIX);
}

bool isSafeFolderName(const string& name) {
    if (name.empty() || name == "." || name == ".." || name[name.size() - 1] == '.' || name[name.size() - 1] == ' ')
        return false;
    const string forbidden = "<>:\"/\\|?*";
    for (size_t i = 0; i < name.size(); ++i) {
        unsigned char character = static_cast<unsigned char>(name[i]);
        if (character < 32 || forbidden.find(name[i]) != string::npos) return false;
    }
    return true;
}

bool isNormalDirectory(const string& path) {
    DWORD attributes = GetFileAttributesA(path.c_str());
    return attributes != INVALID_FILE_ATTRIBUTES &&
           (attributes & FILE_ATTRIBUTE_DIRECTORY) != 0 &&
           (attributes & FILE_ATTRIBUTE_REPARSE_POINT) == 0;
}

bool pathIsInside(const string& parent, const string& child) {
    string prefix = parent;
    if (!prefix.empty() && prefix[prefix.size() - 1] != '\\' && prefix[prefix.size() - 1] != '/') prefix += "\\";
    if (child.size() <= prefix.size()) return false;
    for (size_t i = 0; i < prefix.size(); ++i)
        if (tolower(static_cast<unsigned char>(prefix[i])) != tolower(static_cast<unsigned char>(child[i]))) return false;
    return true;
}

bool validateManifestEntry(const string& desktopPath, const ManifestEntry& entry, string& originalPath, string& copyPath) {
    if (!isSafeFolderName(entry.originalName) || endsWithCopySuffix(entry.originalName) ||
        !isSafeFolderName(entry.copyName) || entry.copyName != entry.originalName + COPY_SUFFIX) return false;
    originalPath = joinPath(desktopPath, entry.originalName);
    copyPath = joinPath(desktopPath, entry.copyName);
    if (!pathIsInside(desktopPath, originalPath) || !pathIsInside(desktopPath, copyPath)) return false;
    string originalPart = originalPath.substr(desktopPath.size());
    string copyPart = copyPath.substr(desktopPath.size());
    while (!originalPart.empty() && (originalPart[0] == '\\' || originalPart[0] == '/')) originalPart.erase(0, 1);
    while (!copyPart.empty() && (copyPart[0] == '\\' || copyPart[0] == '/')) copyPart.erase(0, 1);
    return !originalPart.empty() && !copyPart.empty() &&
           originalPart.find('\\') == string::npos && originalPart.find('/') == string::npos &&
           copyPart.find('\\') == string::npos && copyPart.find('/') == string::npos;
}

bool loadManifest(const string& manifestPath, vector<ManifestEntry>& entries, bool& missing) {
    entries.clear();
    missing = false;
    DWORD attributes = GetFileAttributesA(manifestPath.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES) {
        DWORD errorCode = GetLastError();
        if (errorCode == ERROR_FILE_NOT_FOUND || errorCode == ERROR_PATH_NOT_FOUND) {
            missing = true;
            return true;
        }
        return false;
    }
    if ((attributes & FILE_ATTRIBUTE_DIRECTORY) != 0 || (attributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0) return false;

    ifstream input(manifestPath.c_str());
    if (!input) return false;
    string line;
    while (getline(input, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);
        if (line.empty()) continue;
        size_t separator = line.find('|');
        if (separator == string::npos || line.find('|', separator + 1) != string::npos) return false;
        ManifestEntry entry;
        entry.originalName = line.substr(0, separator);
        entry.copyName = line.substr(separator + 1);
        if (!isSafeFolderName(entry.originalName) || endsWithCopySuffix(entry.originalName) ||
            !isSafeFolderName(entry.copyName) || entry.copyName != entry.originalName + COPY_SUFFIX) return false;
        for (size_t i = 0; i < entries.size(); ++i)
            if (equalsIgnoreCase(entries[i].originalName, entry.originalName)) return false;
        entries.push_back(entry);
    }
    return !input.bad();
}

bool hasManifestEntry(const vector<ManifestEntry>& entries, const string& originalName) {
    for (size_t i = 0; i < entries.size(); ++i)
        if (equalsIgnoreCase(entries[i].originalName, originalName)) return true;
    return false;
}

bool appendManifestEntry(const string& manifestPath, const ManifestEntry& entry) {
    fstream output(manifestPath.c_str(), ios::out | ios::app);
    if (!output) return false;
    output << entry.originalName << "|" << entry.copyName << "\n";
    return output.good();
}

bool copyDirectoryContents(const string& sourcePath, const string& destinationPath) {
    string searchPattern = joinPath(sourcePath, "*");
    WIN32_FIND_DATAA findData;
    HANDLE search = FindFirstFileA(searchPattern.c_str(), &findData);
    if (search == INVALID_HANDLE_VALUE) return false;

    bool success = true;
    do {
        string name = findData.cFileName;
        if (name == "." || name == "..") continue;
        // Reparse points include junctions and symbolic links. Never follow or copy them.
        if ((findData.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0) continue;
        string sourceChild = joinPath(sourcePath, name);
        string destinationChild = joinPath(destinationPath, name);
        if ((findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
            if (!CreateDirectoryA(destinationChild.c_str(), NULL) ||
                !copyDirectoryContents(sourceChild, destinationChild)) success = false;
        } else if (!CopyFileA(sourceChild.c_str(), destinationChild.c_str(), TRUE)) {
            success = false;
        }
    } while (FindNextFileA(search, &findData));
    DWORD lastError = GetLastError();
    FindClose(search);
    if (lastError != ERROR_NO_MORE_FILES) success = false;
    return success;
}

bool copyDirectory(const string& sourcePath, const string& destinationPath) {
    if (!isNormalDirectory(sourcePath) || !CreateDirectoryA(destinationPath.c_str(), NULL)) return false;
    return copyDirectoryContents(sourcePath, destinationPath);
}

bool containsReparsePoint(const string& directoryPath) {
    string searchPattern = joinPath(directoryPath, "*");
    WIN32_FIND_DATAA findData;
    HANDLE search = FindFirstFileA(searchPattern.c_str(), &findData);
    if (search == INVALID_HANDLE_VALUE) return true;
    bool found = false;
    do {
        string name = findData.cFileName;
        if (name == "." || name == "..") continue;
        if ((findData.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0) {
            found = true;
            break;
        }
        if ((findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0 &&
            containsReparsePoint(joinPath(directoryPath, name))) {
            found = true;
            break;
        }
    } while (FindNextFileA(search, &findData));
    FindClose(search);
    return found;
}

bool removeCreatedCopy(const string& directoryPath) {
    if (!isNormalDirectory(directoryPath) || containsReparsePoint(directoryPath)) return false;
    string searchPattern = joinPath(directoryPath, "*");
    WIN32_FIND_DATAA findData;
    HANDLE search = FindFirstFileA(searchPattern.c_str(), &findData);
    if (search == INVALID_HANDLE_VALUE) return false;
    bool success = true;
    do {
        string name = findData.cFileName;
        if (name == "." || name == "..") continue;
        string childPath = joinPath(directoryPath, name);
        if ((findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
            if (!removeCreatedCopy(childPath)) success = false;
        } else if (!DeleteFileA(childPath.c_str())) {
            success = false;
        }
    } while (FindNextFileA(search, &findData));
    DWORD lastError = GetLastError();
    FindClose(search);
    if (lastError != ERROR_NO_MORE_FILES) success = false;
    if (success && !RemoveDirectoryA(directoryPath.c_str())) success = false;
    return success;
}

bool getEligibleFolders(const string& desktopPath, vector<string>& folderNames) {
    folderNames.clear();
    WIN32_FIND_DATAA findData;
    HANDLE search = FindFirstFileA(joinPath(desktopPath, "*").c_str(), &findData);
    if (search == INVALID_HANDLE_VALUE) return false;
    bool success = true;
    do {
        string name = findData.cFileName;
        if (name == "." || name == "..") continue;
        if ((findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0) continue;
        if ((findData.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0) continue;
        if (equalsIgnoreCase(name, MANIFEST_NAME) || endsWithCopySuffix(name)) continue;
        if (!isSafeFolderName(name)) continue;
        folderNames.push_back(name);
    } while (FindNextFileA(search, &findData));
    DWORD lastError = GetLastError();
    FindClose(search);
    if (lastError != ERROR_NO_MORE_FILES) success = false;
    return success;
}

int main() {
    string desktopPath;
    if (!getDesktopPath(desktopPath)) {
        cout << "Error: Windows could not locate the Desktop. No folders were changed.\n";
        return 1;
    }

    vector<ManifestEntry> entries;
    bool manifestMissing = false;
    string manifestPath = joinPath(desktopPath, MANIFEST_NAME);
    if (!loadManifest(manifestPath, entries, manifestMissing)) {
        cout << "Error: the manifest is invalid or inaccessible. No folders were copied.\n";
        return 1;
    }
    if (manifestMissing) {
        ofstream createManifest(manifestPath.c_str());
        if (!createManifest) {
            cout << "Error: could not create the manifest. No folders were copied.\n";
            return 1;
        }
    }

    vector<string> folderNames;
    if (!getEligibleFolders(desktopPath, folderNames)) {
        cout << "Error: could not scan the Desktop folders. Check access permissions.\n";
        return 1;
    }

    int duplicated = 0;
    int skipped = 0;
    int failed = 0;
    cout << "Desktop folder copy report\n\n";
    for (size_t i = 0; i < folderNames.size(); ++i) {
        ManifestEntry entry;
        entry.originalName = folderNames[i];
        entry.copyName = folderNames[i] + COPY_SUFFIX;
        string originalPath, copyPath;
        if (!validateManifestEntry(desktopPath, entry, originalPath, copyPath)) {
            ++skipped;
            cout << folderNames[i] << " - Skipped (unsafe folder name).\n";
            continue;
        }

        DWORD copyAttributes = GetFileAttributesA(copyPath.c_str());
        if (copyAttributes != INVALID_FILE_ATTRIBUTES) {
            ++skipped;
            if (hasManifestEntry(entries, entry.originalName))
                cout << folderNames[i] << " - Skipped (copy already recorded; not overwritten).\n";
            else
                cout << folderNames[i] << " - Skipped (destination already exists; not overwritten).\n";
            continue;
        }

        if (!copyDirectory(originalPath, copyPath)) {
            if (isNormalDirectory(copyPath)) removeCreatedCopy(copyPath);
            ++failed;
            cout << folderNames[i] << " - Failed to copy.\n";
            continue;
        }

        if (!hasManifestEntry(entries, entry.originalName) && !appendManifestEntry(manifestPath, entry)) {
            removeCreatedCopy(copyPath);
            ++failed;
            cout << folderNames[i] << " - Failed to write manifest; new copy removed.\n";
            continue;
        }
        entries.push_back(entry);
        ++duplicated;
        cout << "Original: " << originalPath << "\n"
             << "Duplicate: " << copyPath << "\n"
             << "Status: copied successfully\n\n";
    }

    if (folderNames.empty()) cout << "No eligible original folders were found.\n";
    cout << "Report totals\n"
         << "Duplicated: " << duplicated << "\n"
         << "Skipped: " << skipped << "\n"
         << "Failed: " << failed << "\n";
    return failed == 0 ? 0 : 1;
}
