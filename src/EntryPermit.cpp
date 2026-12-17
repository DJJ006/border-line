#include "EntryPermit.hpp"
#include <iostream>

EntryPermit::EntryPermit(const std::string& ownerName, const std::string& docNumber, int expiryYear, const std::string& purpose) : Document(ownerName, docNumber, expiryYear), purpose(purpose){}

const std::string& EntryPermit::getPurpose() const{
    return purpose;
}

std::string EntryPermit::getDocType() const{
    return "ENTRY PERMIT";
}

void EntryPermit::display() const{
    std::cout << "---- " << getDocType() << " ----\n"
              << "Owner:   " << getOwnerName() << "\n"
              << "Purpose: " << purpose << "\n"
              << "Ref/No:  " << getDocNumber() << "\n"
              << "Expires: " << getExpiryYear() << "\n";
}