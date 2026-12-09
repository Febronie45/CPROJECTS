#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include "Book.h"
#include "Patron.h"
#include "Transaction.h"
#include "Library.h"

int readInteger(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) { std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); return value; }
        std::cout << "Please enter a valid whole number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

int main() {
    Library library;
    bool running = true;
    while (running) {
        std::cout << "\n===== Library Management System =====\n"
                  << "1. Add a book\n2. Add a patron\n3. Display all books\n4. Display all patrons\n"
                  << "5. Check out a book\n6. Check in a book\n7. Display all transactions\n"
                  << "8. Display patrons who owe fees\n9. Exit\n";
        int choice = readInteger("Choose an option: ");
        switch (choice) {
            case 1: {
                std::string isbn, title, author;
                std::cout << "ISBN: "; std::getline(std::cin, isbn);
                std::cout << "Title: "; std::getline(std::cin, title);
                std::cout << "Author: "; std::getline(std::cin, author);
                int year = readInteger("Copyright year: ");
                int genreChoice;
                do {
                    genreChoice = readInteger("Genre (1 Fiction, 2 Nonfiction, 3 Periodical, 4 Biography, 5 Children): ");
                    if (genreChoice < 1 || genreChoice > 5) std::cout << "Choose a genre from 1 to 5.\n";
                } while (genreChoice < 1 || genreChoice > 5);
                library.addBook(Book(isbn, title, author, year, static_cast<Genre>(genreChoice - 1)));
                break;
            }
            case 2: {
                std::string username, card;
                std::cout << "Username: "; std::getline(std::cin, username);
                std::cout << "Card number: "; std::getline(std::cin, card);
                int fees = readInteger("Initial owed fees: ");
                if (fees < 0) { std::cout << "Fees cannot be negative; using 0.\n"; fees = 0; }
                library.addPatron(Patron(username, card, fees));
                break;
            }
            case 3: library.displayBooks(); break;
            case 4: library.displayPatrons(); break;
            case 5: {
                std::string isbn, card, date;
                std::cout << "Book ISBN: "; std::getline(std::cin, isbn);
                std::cout << "Patron card number: "; std::getline(std::cin, card);
                std::cout << "Date (for example YYYY-MM-DD): "; std::getline(std::cin, date);
                library.checkOutBook(isbn, card, date);
                break;
            }
            case 6: {
                std::string isbn, date;
                std::cout << "Book ISBN: "; std::getline(std::cin, isbn);
                std::cout << "Date (for example YYYY-MM-DD): "; std::getline(std::cin, date);
                library.checkInBook(isbn, date);
                break;
            }
            case 7: library.displayTransactions(); break;
            case 8: {
                std::vector<std::string> owing = library.patronsOwingFees();
                if (owing.empty()) std::cout << "No patrons currently owe fees.\n";
                else {
                    std::cout << "Patrons who owe fees:\n";
                    for (std::size_t i = 0; i < owing.size(); ++i) std::cout << "- " << owing[i] << "\n";
                }
                break;
            }
            case 9: running = false; std::cout << "Goodbye.\n"; break;
            default: std::cout << "Invalid menu selection. Choose a number from 1 to 9.\n";
        }
    }
    return 0;
}
