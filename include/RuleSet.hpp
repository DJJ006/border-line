#ifndef BORDERLINE_RULESET_HPP
#define BORDERLINE_RULESET_HPP

#include "Traveler.hpp"
#include <set>
#include <string>

struct EvaluationResult{
    bool shouldApprove;
    std::string reason;
};

class RuleSet{
private:
    int currentYear;
    std::string homeCountry;
    std::set<std::string> bannedCountries;
    std::set<std::string> allowedPurposes;
    int rewardPoints;
    int penaltyPoints;
    int maxMistakes;

    void applyDefaults();
    void applyRuleLine(const std::string& key, const std::string& value, int lineNumber, const std::string& filePath);
    static std::set<std::string> parseCsvSet(const std::string& rawValue);

public:
    RuleSet();

    bool loadFromFile(const std::string& filePath);
    EvaluationResult evaluate(const Traveler& traveler) const;

    int getCurrentYear() const;
    const std::string& getHomeCountry() const;
    const std::set<std::string>& getBannedCountries() const;
    const std::set<std::string>& getAllowedPurposes() const;
    int getRewardPoints() const;
    int getPenaltyPoints() const;
    int getMaxMistakes() const;

    void displayRules() const;
};

#endif