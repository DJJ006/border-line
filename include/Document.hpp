#ifndef BORDERLINE_DOCUMENT_HPP
#define BORDERLINE_DOCUMENT_HPP

#include <string>

class Document{

    private:
        std::string ownerName;
        std::string docNumber;
        int expiryYear;

    protected:
        void setOwnerName(const std::string& name);
        void setDocNumber(const std::string& number);
        void setExpiryYear(int year);

    public:
        Document(const std::string& ownerName, const std::string& docNumber, int expiryYear);
        virtual ~Document() = default;

        const std::string& getOwnerName() const;
        const std::string& getDocNumber() const;
        int getExpiryYear() const;

        bool isExpired(int currentYear) const;
        virtual std::string getDocType() const = 0;
        virtual void display() const = 0;
};

 #endif