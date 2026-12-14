#ifndef BORDERLINE_ENTRY_PERMIT_HPP
#define BORDERLINE_ENTRY_PERMIT_HPP

#include "Document.hpp"
#include <string>

class EntryPermit : public Document{
private:
    std::string purpose;

public:
    EntryPermit(const std::string& ownerName, const std::string& docNumber, int expiryYear, const std::string& purpose);

    const std::string& getPurpose() const;

    std::string getDocType() const override;
    void display() const override;
};

#endif