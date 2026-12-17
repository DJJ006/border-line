#include "RuleSet.hpp"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>

namespace{

std::string trim(const std::string& text){
    std::size_t start = 0;
    while(start < text.size() && std::isspace(static_cast<unsigned char>(text[start]))){
        ++start;
    }

    std::size_t end = text.size();
    while(end > start && std::isspace(static_cast<unsigned char>(text[end - 1]))){
        --end;
    }

    return text.substr(start, end - start);
}

std::string toUpper(std::string text){
    for(char& ch : text){
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return text;
}

bool parseIntStrict(const std::string& raw, int& outValue){
    std::string cleaned = trim(raw);
    if(cleaned.empty()){
        return false;
    }

    std::size_t idx = 0;
    if(cleaned[idx] == '+' || cleaned[idx] == '-'){
        ++idx;
    }
    if(idx >= cleaned.size()){
        return false;
    }
    for(; idx < cleaned.size(); ++idx){
        if (!std::isdigit(static_cast<unsigned char>(cleaned[idx]))){
            return false;
        }
    }

    try{
        outValue = std::stoi(cleaned);
        return true;
    }catch (...){
        return false;
    }
}

}

RuleSet::RuleSet(){
    applyDefaults();
}

void RuleSet::applyDefaults(){
    currentYear = 2026;
    homeCountry = "LVA";
    bannedCountries = {"KRA", "VEC"};
    allowedPurposes = {"WORK", "TRANSIT"};
    rewardPoints = 10;
    penaltyPoints = 15;
    maxMistakes = 3;
}

std::set<std::string> RuleSet::parseCsvSet(const std::string& rawValue){
    std::set<std::string> result;
    std::stringstream ss(rawValue);
    std::string item;

    while(std::getline(ss, item, ',')){
        std::string token = toUpper(trim(item));
        if (!token.empty() && token != "NONE" && token != "-"){
            result.insert(token);
        }
    }

    return result;
}

void RuleSet::applyRuleLine(const std::string& key, const std::string& value, int lineNumber, const std::string& filePath){
    std::string upperKey = toUpper(trim(key));
    std::string cleanedVal = trim(value);

    if(upperKey == "CURRENT_YEAR"){
        int year = 0;
        if(parseIntStrict(cleanedVal, year) && year >= 1900 && year <= 2100){
            currentYear = year;
        }else{
            std::cerr << "Warning (" << filePath << ":" << lineNumber
                      << "): invalid CURRENT_YEAR '" << cleanedVal << "', keeping " << currentYear << ".\n";
        }
    }else if(upperKey == "HOME_COUNTRY"){
        std::string code = toUpper(cleanedVal);
        if(!code.empty()){
            homeCountry = code;
        }else{
            std::cerr << "Warning (" << filePath << ":" << lineNumber
                      << "): empty HOME_COUNTRY, keeping '" << homeCountry << "'.\n";
        }
    }else if(upperKey == "BANNED_COUNTRIES"){
        bannedCountries = parseCsvSet(cleanedVal);
    }else if(upperKey == "ALLOWED_PURPOSES"){
        allowedPurposes = parseCsvSet(cleanedVal);
    }else if(upperKey == "REWARD_POINTS"){
        int pts = 0;
        if(parseIntStrict(cleanedVal, pts) && pts > 0){
            rewardPoints = pts;
        }else{
            std::cerr << "Warning (" << filePath << ":" << lineNumber
                      << "): invalid REWARD_POINTS '" << cleanedVal << "', keeping " << rewardPoints << ".\n";
        }
    }else if(upperKey == "PENALTY_POINTS"){
        int pts = 0;
        if(parseIntStrict(cleanedVal, pts) && pts > 0){
            penaltyPoints = pts;
        }else{
            std::cerr << "Warning (" << filePath << ":" << lineNumber
                      << "): invalid PENALTY_POINTS '" << cleanedVal << "', keeping " << penaltyPoints << ".\n";
        }
    }else if(upperKey == "MAX_MISTAKES"){
        int maxErr = 0;
        if(parseIntStrict(cleanedVal, maxErr) && maxErr > 0){
            maxMistakes = maxErr;
        }else{
            std::cerr << "Warning (" << filePath << ":" << lineNumber
                      << "): invalid MAX_MISTAKES '" << cleanedVal << "', keeping " << maxMistakes << ".\n";
        }
    }else{
        std::cerr << "Warning (" << filePath << ":" << lineNumber
                  << "): unknown rule key '" << key << "', ignoring.\n";
    }
}

bool RuleSet::loadFromFile(const std::string& filePath){
    applyDefaults();

    std::ifstream file(filePath);
    if(!file.is_open()){
        std::cerr << "Warning: could not open rules file '" << filePath
                  << "'. Using default rules.\n";
        return false;
    }

    std::string line;
    int lineNumber = 0;

    while(std::getline(file, line)){
        ++lineNumber;
        std::string cleaned = trim(line);
        if (cleaned.empty() || cleaned[0] == '#'){
            continue;
        }

        std::size_t eqPos = cleaned.find('=');
        if (eqPos == std::string::npos){
            std::cerr << "Warning (" << filePath << ":" << lineNumber
                      << "): malformed rule line (missing '='), skipping.\n";
            continue;
        }

        std::string key = cleaned.substr(0, eqPos);
        std::string value = cleaned.substr(eqPos + 1);
        applyRuleLine(key, value, lineNumber, filePath);
    }

    return true;
}

EvaluationResult RuleSet::evaluate(const Traveler& traveler) const{
    const Passport* passport = traveler.getPassport();
    if(!passport){
        return {false, "Missing passport."};
    }

    if(passport->isExpired(currentYear)){
        return {false, "Passport expired (expires " + std::to_string(passport->getExpiryYear()) +
                       ", current year " + std::to_string(currentYear) + ")."};
    }

    std::string country = toUpper(passport->getCountryCode());
    if(bannedCountries.find(country) != bannedCountries.end()){
        return {false, "Country '" + country + "' is currently banned."};
    }

    bool isCitizen = (country == toUpper(homeCountry));
    if(!isCitizen){
        const EntryPermit* permit = traveler.getPermit();
        if (!permit){
            return {false, "Foreign traveler requires an entry permit."};
        }

        if (permit->isExpired(currentYear)){
            return {false, "Entry permit expired (expires " + std::to_string(permit->getExpiryYear()) +
                           ", current year " + std::to_string(currentYear) + ")."};
        }

        std::string purpose = toUpper(permit->getPurpose());
        if (allowedPurposes.find(purpose) == allowedPurposes.end()){
            return {false, "Purpose '" + purpose + "' is not allowed today."};
        }
    }

    return {true, "All documents and rules are valid."};
}

int RuleSet::getCurrentYear() const{
    return currentYear;
}

const std::string& RuleSet::getHomeCountry() const{
    return homeCountry;
}

const std::set<std::string>& RuleSet::getBannedCountries() const{
    return bannedCountries;
}

const std::set<std::string>& RuleSet::getAllowedPurposes() const{
    return allowedPurposes;
}

int RuleSet::getRewardPoints() const{
    return rewardPoints;
}

int RuleSet::getPenaltyPoints() const{
    return penaltyPoints;
}

int RuleSet::getMaxMistakes() const{
    return maxMistakes;
}

void RuleSet::displayRules() const{
    std::cout << "=== CURRENT RULES (Year: " << currentYear
              << " | Home: " << homeCountry << ") ===\n";

    std::cout << "Banned countries: ";
    if(bannedCountries.empty()){
        std::cout << "NONE";
    }else{
        bool first = true;
        for(const auto& c : bannedCountries){
            if(!first) std::cout << ", ";
            std::cout << c;
            first = false;
        }
    }
    std::cout << "\n";

    std::cout << "Allowed purposes (foreigners): ";
    if(allowedPurposes.empty()){
        std::cout << "NONE";
    }else{
        bool first = true;
        for(const auto& p : allowedPurposes){
            if(!first) std::cout << ", ";
            std::cout << p;
            first = false;
        }
    }
    std::cout << "\n";

    std::cout << "Scoring: +" << rewardPoints << " pts / -" << penaltyPoints
              << " pts (Max mistakes: " << maxMistakes << ")\n";
}