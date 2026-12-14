#ifndef BORDERLINE_GAME_HPP
#define BORDERLINE_GAME_HPP

#include "RuleSet.hpp"
#include "Traveler.hpp"
#include <cstddef>
#include <string>
#include <vector>

class Game{
private:
    std::string rulesFilePath;
    std::string travelersFilePath;
    std::string saveFilePath;

    RuleSet rules;
    std::vector<Traveler> travelers;

    int day;
    int score;
    int mistakes;
    std::size_t currentTravelerIndex;

    bool loadTravelersFromFile(const std::string& filePath);
    void loadFallbackTravelers();
    bool loadProgressFromFile(const std::string& filePath);
    bool saveProgressToFile(const std::string& filePath) const;

    void renderHud() const;
    void handleDecision(bool playerApproved);
    void resetProgress();

public:
    Game(const std::string& rulesPath = "data/rules.txt", const std::string& travelersPath = "data/travelers.txt", const std::string& savePath = "data/save.txt");

    bool initialize();
    void reloadData();
    void run();

    int getDay() const;
    int getScore() const;
    int getMistakes() const;
};

#endif