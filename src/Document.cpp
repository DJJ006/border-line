#include "Document.hpp"

Document::Document(const std::string& ownerName, const std::string& docNumber, int expiryYear)
    : ownerName(ownerName), docNumber(docNumber), expiryYear(expiryYear){}

void Document::setOwnerName(const std::string& name){
    ownerName = name;
}

void Document::setDocNumber(const std::string& number){
    docNumber = number;
}

void Document::setExpiryYear(int year){
    expiryYear = year;
}

const std::string& Document::getOwnerName() const{
    return ownerName;
}

const std::string& Document::getDocNumber() const{
    return docNumber;
}

int Document::getExpiryYear() const{
    return expiryYear;
}

bool Document::isExpired(int currentYear) const{
    return expiryYear < currentYear;
}