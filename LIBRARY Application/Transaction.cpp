#include "Transaction.h"

Transaction::Transaction(const Book& transactionBook, const Patron& transactionPatron,
                         Activity transactionActivity, const std::string& transactionDate)
    : book(transactionBook), patron(transactionPatron), activity(transactionActivity), date(transactionDate) {}
Book Transaction::getBook() const { return book; }
Patron Transaction::getPatron() const { return patron; }
Activity Transaction::getActivity() const { return activity; }
std::string Transaction::getDate() const { return date; }
