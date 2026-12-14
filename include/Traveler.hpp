#ifndef BORDERLINE_TRAVELER_HPP
#define BORDERLINE_TRAVELER_HPP

#include "Passport.hpp"
#include "EntryPermit.hpp"
#include <memory>
#include <string>

class Traveler{
private:
    std::string name;
    std::unique_ptr<Passport> passport;
    std::unique_ptr<EntryPermit> permit;

public:
    Traveler(const std::string& name, std::unique_ptr<Passport> passport, std::unique_ptr<EntryPermit> permit = nullptr);

    const std::string& getName() const;
    bool hasPassport() const;
    bool hasPermit() const;

    const Passport* getPassport() const;
    const EntryPermit* getPermit() const;

    void showDocuments() const;
};

#endif