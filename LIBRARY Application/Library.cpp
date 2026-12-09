#include "Library.h"
#include <iostream>

void Library::addBook(const Book& newBook) {
    for (std::size_t i = 0; i < books.size(); ++i) {
        if (books[i] == newBook) {
            std::cout << "A book with that ISBN already exists.\n";
            return;
        }
    }
    books.push_back(newBook);
    std::cout << "Book added successfully.\n";
}

void Library::addPatron(const Patron& newPatron) {
    for (std::size_t i = 0; i < patrons.size(); ++i) {
        if (patrons[i].getCardNumber() == newPatron.getCardNumber()) {
            std::cout << "A patron with that card number already exists.\n";
            return;
        }
    }
    patrons.push_back(newPatron);
    std::cout << "Patron added successfully.\n";
}

void Library::checkOutBook(const std::string& bookIsbn, const std::string& cardNumber, const std::string& date) {
    int bookIndex = findBook(bookIsbn);
    int patronIndex = findPatron(cardNumber);
    if (bookIndex == -1) { std::cout << "Error: book not found.\n"; return; }
    if (patronIndex == -1) { std::cout << "Error: patron not found.\n"; return; }
    if (books[bookIndex].isCheckedOut()) { std::cout << "Error: book is already checked out.\n"; return; }
    if (patrons[patronIndex].owesFees()) { std::cout << "Error: patron owes fees and cannot check out a book.\n"; return; }
    books[bookIndex].checkOut();
    transactions.push_back(Transaction(books[bookIndex], patrons[patronIndex], check_out_activity, date));
    std::cout << "Book checked out successfully.\n";
}

void Library::checkInBook(const std::string& bookIsbn, const std::string& date) {
    int bookIndex = findBook(bookIsbn);
    if (bookIndex == -1) { std::cout << "Error: book not found.\n"; return; }
    if (!books[bookIndex].isCheckedOut()) { std::cout << "Error: book is not checked out.\n"; return; }

    // Find the patron from the most recent successful checkout of this book.
    int patronIndex = -1;
    for (int i = static_cast<int>(transactions.size()) - 1; i >= 0; --i) {
        if (transactions[i].getBook().getISBN() == bookIsbn &&
            transactions[i].getActivity() == check_out_activity) {
            patronIndex = findPatron(transactions[i].getPatron().getCardNumber());
            break;
        }
    }
    books[bookIndex].checkIn();
    // Keep a safe transaction record even if its original patron cannot be found.
    Patron associatedPatron;
    if (patronIndex != -1) associatedPatron = patrons[patronIndex];
    transactions.push_back(Transaction(books[bookIndex], associatedPatron, check_in_activity, date));
    if (patronIndex == -1)
        std::cout << "Book checked in successfully. No associated patron was found; the transaction records an unknown patron.\n";
    else
        std::cout << "Book checked in successfully.\n";
}

std::vector<std::string> Library::patronsOwingFees() const {
    std::vector<std::string> usernames;
    for (std::size_t i = 0; i < patrons.size(); ++i)
        if (patrons[i].owesFees()) usernames.push_back(patrons[i].getUsername());
    return usernames;
}

void Library::displayBooks() const {
    if (books.empty()) { std::cout << "No books in the library.\n"; return; }
    for (std::size_t i = 0; i < books.size(); ++i) {
        std::cout << "\n" << books[i] << "\nCopyright year: " << books[i].getCopyrightYear()
                  << "\nStatus: " << (books[i].isCheckedOut() ? "Checked out" : "Available") << "\n";
    }
}

void Library::displayPatrons() const {
    if (patrons.empty()) { std::cout << "No patrons in the library.\n"; return; }
    for (std::size_t i = 0; i < patrons.size(); ++i)
        std::cout << "Username: " << patrons[i].getUsername() << "\nCard number: "
                  << patrons[i].getCardNumber() << "\nOwed fees: " << patrons[i].getOwedFees() << "\n\n";
}

void Library::displayTransactions() const {
    if (transactions.empty()) { std::cout << "No transactions recorded.\n"; return; }
    for (std::size_t i = 0; i < transactions.size(); ++i) {
        std::cout << "Activity: " << (transactions[i].getActivity() == check_out_activity ? "Check out" : "Check in")
                  << "\nDate: " << transactions[i].getDate() << "\n" << transactions[i].getBook()
                  << "\nPatron: " << transactions[i].getPatron().getUsername() << " ("
                  << transactions[i].getPatron().getCardNumber() << ")\n\n";
    }
}

int Library::findBook(const std::string& isbn) const {
    for (std::size_t i = 0; i < books.size(); ++i)
        if (books[i].getISBN() == isbn) return static_cast<int>(i);
    return -1;
}

int Library::findPatron(const std::string& cardNumber) const {
    for (std::size_t i = 0; i < patrons.size(); ++i)
        if (patrons[i].getCardNumber() == cardNumber) return static_cast<int>(i);
    return -1;
}
