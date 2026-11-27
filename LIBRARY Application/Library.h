#ifndef LIBRARY_H
#define LIBRARY_H

#include <string>
#include <vector>
#include "Book.h"
#include "Patron.h"
#include "Transaction.h"

class Library {
private:
    std::vector<Book> books;
    std::vector<Patron> patrons;
    std::vector<Transaction> transactions;
    int findBook(const std::string& isbn) const;
    int findPatron(const std::string& cardNumber) const;
public:
    void addBook(const Book& newBook);
    void addPatron(const Patron& newPatron);
    void checkOutBook(const std::string& bookIsbn, const std::string& cardNumber, const std::string& date);
    void checkInBook(const std::string& bookIsbn, const std::string& date);
    std::vector<std::string> patronsOwingFees() const;
    void displayBooks() const;
    void displayPatrons() const;
    void displayTransactions() const;
};

#endif
