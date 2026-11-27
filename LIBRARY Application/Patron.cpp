#include "Patron.h"

Patron::Patron() : username(""), cardNumber(""), owedFees(0) {}
Patron::Patron(const std::string& patronUsername, const std::string& patronCard, int fees)
    : username(patronUsername), cardNumber(patronCard), owedFees(fees) {}
std::string Patron::getUsername() const { return username; }
std::string Patron::getCardNumber() const { return cardNumber; }
int Patron::getOwedFees() const { return owedFees; }
bool Patron::owesFees() const { return owedFees > 0; }
void Patron::setOwedFees(int fees) { owedFees = fees; }
