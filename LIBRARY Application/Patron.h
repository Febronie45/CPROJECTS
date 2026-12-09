#ifndef PATRON_H
#define PATRON_H

#include <string>

class Patron {
private:
    std::string username;
    std::string cardNumber;
    int owedFees;
public:
    Patron();
    Patron(const std::string& patronUsername, const std::string& patronCard, int fees);
    std::string getUsername() const;
    std::string getCardNumber() const;
    int getOwedFees() const;
    bool owesFees() const;
    void setOwedFees(int fees);
};

#endif
