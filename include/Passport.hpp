#ifndef BORDERLINE_PASSPORT_HPP
#define BORDERLINE_PASSPORT_HPP

#include "Document.hpp"
#include <string>

class Passport : public Document{
private:
    std::string countryCode;

public:
    Passport(const std::string& ownerName, const std::string& docNumber, int expiryYear, const std::string& countryCode);

    const std::string& getCountryCode() const;

    std::string getDocType() const override;
    void display() const override;
};

#endif