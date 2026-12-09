#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include "Book.h"
#include "Patron.h"

enum Activity { check_out_activity, check_in_activity };

class Transaction {
private:
    Book book;
    Patron patron;
    Activity activity;
    std::string date;
public:
    Transaction(const Book& transactionBook, const Patron& transactionPatron,
                Activity transactionActivity, const std::string& transactionDate);
    Book getBook() const;
    Patron getPatron() const;
    Activity getActivity() const;
    std::string getDate() const;
};

#endif
