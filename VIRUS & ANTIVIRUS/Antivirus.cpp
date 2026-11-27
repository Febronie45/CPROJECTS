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

bool validateEntryPaths(const string& desktopPath, const ManifestEntry& entry,
                        string& originalPath, string& copyPath) {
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

bool containsReparsePoint(const string& directoryPath) {
    WIN32_FIND_DATAA findData;
    HANDLE search = FindFirstFileA(joinPath(directoryPath, "*").c_str(), &findData);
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

bool removeDirectoryTree(const string& directoryPath, DWORD& failureCode) {
    failureCode = ERROR_SUCCESS;
    DWORD directoryAttributes = GetFileAttributesA(directoryPath.c_str());
    if (directoryAttributes == INVALID_FILE_ATTRIBUTES) {
        failureCode = GetLastError();
        return false;
    }
    if ((directoryAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0 ||
        (directoryAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0 || containsReparsePoint(directoryPath)) {
        failureCode = ERROR_ACCESS_DENIED;
        return false;
    }
    WIN32_FIND_DATAA findData;
    HANDLE search = FindFirstFileA(joinPath(directoryPath, "*").c_str(), &findData);
    if (search == INVALID_HANDLE_VALUE) {
        failureCode = GetLastError();
        return false;
    }
    bool success = true;
    do {
        string name = findData.cFileName;
        if (name == "." || name == "..") continue;
        string childPath = joinPath(directoryPath, name);
        DWORD childAttributes = GetFileAttributesA(childPath.c_str());
        if (childAttributes == INVALID_FILE_ATTRIBUTES) {
            failureCode = GetLastError();
            success = false;
        } else if ((childAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0) {
            // Never follow or remove links discovered after the initial safety check.
            failureCode = ERROR_ACCESS_DENIED;
            success = false;
        } else if ((childAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
            DWORD childError = ERROR_SUCCESS;
            if (!removeDirectoryTree(childPath, childError)) {
                failureCode = childError;
                success = false;
            }
        } else {
            // CopyFile preserves read-only file attributes. Clear that attribute only
            // inside this already-verified duplicate so Windows can delete the copy.
            if ((childAttributes & FILE_ATTRIBUTE_READONLY) != 0 &&
                !SetFileAttributesA(childPath.c_str(), childAttributes & ~FILE_ATTRIBUTE_READONLY)) {
                failureCode = GetLastError();
                success = false;
            } else if (!DeleteFileA(childPath.c_str())) {
                failureCode = GetLastError();
                success = false;
            }
        }
    } while (FindNextFileA(search, &findData));
    DWORD lastError = GetLastError();
    FindClose(search);
    if (lastError != ERROR_NO_MORE_FILES) {
        failureCode = lastError;
        success = false;
    }
    if (success && (directoryAttributes & FILE_ATTRIBUTE_READONLY) != 0 &&
        !SetFileAttributesA(directoryPath.c_str(), directoryAttributes & ~FILE_ATTRIBUTE_READONLY)) {
        failureCode = GetLastError();
        success = false;
    }
    if (success && !RemoveDirectoryA(directoryPath.c_str())) {
        failureCode = GetLastError();
        success = false;
    }
    return success;
}

bool writeManifest(const string& manifestPath, const vector<ManifestEntry>& entries) {
    DWORD attributes = GetFileAttributesA(manifestPath.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES || (attributes & FILE_ATTRIBUTE_DIRECTORY) != 0 ||
        (attributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0) return false;
    if ((attributes & FILE_ATTRIBUTE_READONLY) != 0 &&
        !SetFileAttributesA(manifestPath.c_str(), attributes & ~FILE_ATTRIBUTE_READONLY)) return false;
    fstream output(manifestPath.c_str(), ios::out | ios::trunc);
    if (!output) return false;
    for (size_t i = 0; i < entries.size(); ++i)
        output << entries[i].originalName << "|" << entries[i].copyName << "\n";
    return output.good();
}

int main() {
    string desktopPath;
    if (!getDesktopPath(desktopPath)) {
        cout << "Error: Windows could not locate the Desktop. No folders were removed.\n";
        return 1;
    }
    string manifestPath = joinPath(desktopPath, MANIFEST_NAME);
    vector<ManifestEntry> entries;
    bool manifestMissing = false;
    if (!loadManifest(manifestPath, entries, manifestMissing) || manifestMissing) {
        cout << "Error: manifest is missing or invalid. No folders were removed.\n";
        return 1;
    }

    vector<ManifestEntry> remainingEntries;
    int detected = 0;
    int removed = 0;
    int skipped = 0;
    cout << "Desktop duplicate cleanup report\n\n";
    for (size_t i = 0; i < entries.size(); ++i) {
        string originalPath, copyPath;
        if (!validateEntryPaths(desktopPath, entries[i], originalPath, copyPath)) {
            ++skipped;
            remainingEntries.push_back(entries[i]);
            cout << entries[i].copyName << " - Invalid path; left unchanged.\n";
            continue;
        }
        if (!isNormalDirectory(originalPath)) {
            ++skipped;
            remainingEntries.push_back(entries[i]);
            cout << entries[i].copyName << " - Original folder is missing or unsafe; left unchanged.\n";
            continue;
        }
        if (!isNormalDirectory(copyPath)) {
            ++skipped;
            remainingEntries.push_back(entries[i]);
            cout << entries[i].copyName << " - Verified copy is missing or unsafe; left unchanged.\n";
            continue;
        }
        if (containsReparsePoint(copyPath)) {
            ++skipped;
            remainingEntries.push_back(entries[i]);
            cout << entries[i].copyName << " - Contains a junction or symbolic link; left unchanged.\n";
            continue;
        }

        ++detected;
        DWORD removalError = ERROR_SUCCESS;
        if (removeDirectoryTree(copyPath, removalError)) {
            ++removed;
            cout << entries[i].copyName << " - Verified duplicate removed.\n";
        } else {
            ++skipped;
            remainingEntries.push_back(entries[i]);
            cout << entries[i].copyName << " - Could not remove safely (Windows error "
                 << removalError << "); left unchanged.\n";
        }
    }

    if (removed > 0 && !writeManifest(manifestPath, remainingEntries)) {
        cout << "Warning: removed folders, but could not update the manifest.\n";
        cout << "Duplicates detected: " << detected << "\nDuplicates removed: " << removed
             << "\nSkipped: " << skipped << "\n";
        return 1;
    }
    cout << "\nDuplicates detected: " << detected
         << "\nDuplicates removed: " << removed
         << "\nSkipped: " << skipped << "\n";
    return skipped == 0 ? 0 : 1;
}
