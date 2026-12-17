#include "Passport.hpp"
#include <iostream>

Passport::Passport(const std::string& ownerName, const std::string& docNumber, int expiryYear, const std::string& countryCode) : Document(ownerName, docNumber, expiryYear), countryCode(countryCode){}

const std::string& Passport::getCountryCode() const{
    return countryCode;
}

std::string Passport::getDocType() const{
    return "PASSPORT";
}

void Passport::display() const{
    std::cout << "---- " << getDocType() << " ----\n"
              << "Owner:   " << getOwnerName() << "\n"
              << "Country: " << countryCode << "\n"
              << "No:      " << getDocNumber() << "\n"
              << "Expires: " << getExpiryYear() << "\n";
}