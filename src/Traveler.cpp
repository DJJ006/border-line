#include "Traveler.hpp"
#include <iostream>
#include <utility>

Traveler::Traveler(const std::string& name, std::unique_ptr<Passport> passport,std::unique_ptr<EntryPermit> permit): name(name), passport(std::move(passport)), permit(std::move(permit)){}

const std::string& Traveler::getName() const{
    return name;
}

bool Traveler::hasPassport() const{
    return passport != nullptr;
}

bool Traveler::hasPermit() const{
    return permit != nullptr;
}

const Passport* Traveler::getPassport() const{
    return passport.get();
}

const EntryPermit* Traveler::getPermit() const{
    return permit.get();
}

void Traveler::showDocuments() const{
    std::cout << "Traveler: " <<name<< "\n";

    if(passport){
        const Document* doc = passport.get();
        doc->display();
    }else{
        std::cout << "---- PASSPORT ----\nNo passport presented.\n";
    }

    if(permit){
        const Document* doc = permit.get();
        doc->display();
    }else{
        std::cout << "--- ENTRY PERMIT ---\nNo entry permit presented.\n";
    }
}