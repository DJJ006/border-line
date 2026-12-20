#include "Game.hpp"
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <utility>

namespace{

std::string trim(const std::string& text){
    std::size_t start = 0;
    while (start < text.size() && std::isspace(static_cast<unsigned char>(text[start]))){
        ++start;
    }

    std::size_t end = text.size();
    while (end > start && std::isspace(static_cast<unsigned char>(text[end - 1]))){
        --end;
    }

    return text.substr(start, end - start);
}

std::string toUpper(std::string text){
    for (char& ch : text){
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return text;
}

bool parseIntStrict(const std::string& raw, int& outValue){
    std::string cleaned = trim(raw);
    if (cleaned.empty()){
        return false;
    }

    std::size_t idx = 0;
    if (cleaned[idx] == '+' || cleaned[idx] == '-'){
        ++idx;
    }
    if (idx >= cleaned.size()){
        return false;
    }
    for (; idx < cleaned.size(); ++idx){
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

std::vector<std::string> splitPipe(const std::string& line){
    std::vector<std::string> fields;
    std::stringstream ss(line);
    std::string field;
    while (std::getline(ss, field, '|')){
        fields.push_back(trim(field));
    }
    return fields;
}

}

Game::Game(const std::string& rulesPath,
           const std::string& travelersPath,
           const std::string& savePath)
    : rulesFilePath(rulesPath),
      travelersFilePath(travelersPath),
      saveFilePath(savePath),
      day(1),
      score(0),
      mistakes(0),
      currentTravelerIndex(0){}

void Game::resetProgress(){
    day = 1;
    score = 0;
    mistakes = 0;
    currentTravelerIndex = 0;
}

void Game::loadFallbackTravelers(){
    travelers.clear();

    travelers.emplace_back(
        "Janis Berzins",
        std::make_unique<Passport>("Janis Berzins", "LV-1042", 2029, "LVA"),
        nullptr);

    travelers.emplace_back(
        "Saul Goodman",
        std::make_unique<Passport>("Saul Goodman", "P-4412", 2028, "ORB"),
        std::make_unique<EntryPermit>("Saul Goodman", "V-9001", 2027, "TOURISM"));
}

bool Game::loadTravelersFromFile(const std::string& filePath){
    std::ifstream file(filePath);
    if(!file.is_open()){
        std::cerr << "Warning: could not open travelers file '" << filePath
                  << "'. Using fallback travelers.\n";
        loadFallbackTravelers();
        return false;
    }

    std::vector<Traveler> loaded;
    std::string line;
    int lineNumber = 0;

    while(std::getline(file, line)){
        ++lineNumber;
        std::string cleaned = trim(line);
        if(cleaned.empty() || cleaned[0] == '#'){
            continue;
        }

        std::vector<std::string> fields = splitPipe(cleaned);
        if (fields.size() != 8){
            std::cerr << "Warning (" << filePath << ":" << lineNumber
                      << "): expected 8 fields, got " << fields.size() << ", skipping.\n";
            continue;
        }

        const std::string& name = fields[0];
        const std::string country = toUpper(fields[1]);
        const std::string& passportNo = fields[2];
        int passportExp = 0;
        int hasPermitFlag = 0;
        const std::string& permitNo = fields[5];
        const std::string permitPurpose = toUpper(fields[6]);
        int permitExp = 0;

        if(name.empty() || country.empty() || passportNo.empty()){
            std::cerr << "Warning (" << filePath << ":" << lineNumber
                      << "): missing required passport fields, skipping.\n";
            continue;
        }

        if(!parseIntStrict(fields[3], passportExp) || passportExp < 1900 || passportExp > 2100){
            std::cerr << "Warning (" << filePath << ":" << lineNumber
                      << "): invalid passport expiry year '" << fields[3] << "', skipping.\n";
            continue;
        }

        if(!parseIntStrict(fields[4], hasPermitFlag) || (hasPermitFlag != 0 && hasPermitFlag != 1)){
            std::cerr << "Warning (" << filePath << ":" << lineNumber
                      << "): invalid HasPermit flag '" << fields[4] << "', skipping.\n";
            continue;
        }

        auto passport = std::make_unique<Passport>(name, passportNo, passportExp, country);
        std::unique_ptr<EntryPermit> permit = nullptr;

        if(hasPermitFlag == 1){
            if(!parseIntStrict(fields[7], permitExp) || permitExp < 1900 || permitExp > 2100){
                std::cerr << "Warning (" << filePath << ":" << lineNumber
                          << "): invalid permit expiry year '" << fields[7] << "', skipping.\n";
                continue;
            }
            
        if(permitNo.empty() || permitNo == "-" || permitPurpose.empty() || permitPurpose == "NONE"){
                std::cerr << "Warning (" << filePath << ":" << lineNumber
                          << "): incomplete permit data, skipping.\n";
                continue;
            }
            permit = std::make_unique<EntryPermit>(name, permitNo, permitExp, permitPurpose);
        }

        loaded.emplace_back(name, std::move(passport), std::move(permit));
    }

    if (loaded.empty()){
        std::cerr << "Warning: no valid travelers found in '" << filePath
                  << "'. Using fallback travelers.\n";
        loadFallbackTravelers();
        return false;
    }

    travelers = std::move(loaded);
    return true;
}

bool Game::loadProgressFromFile(const std::string& filePath){
    resetProgress();

    std::ifstream file(filePath);
    if(!file.is_open()){
        return false;
    }

    std::string line;
    int lineNumber = 0;

    while(std::getline(file, line)){
        ++lineNumber;
        std::string cleaned = trim(line);
        if(cleaned.empty() || cleaned[0] == '#'){
            continue;
        }

        std::size_t eqPos = cleaned.find('=');
        if(eqPos == std::string::npos){
            std::cerr << "Warning (" << filePath << ":" << lineNumber
                      << "): malformed save line, skipping.\n";
            continue;
        }

        std::string key = toUpper(trim(cleaned.substr(0, eqPos)));
        std::string value = trim(cleaned.substr(eqPos + 1));
        int parsed = 0;

        if(!parseIntStrict(value, parsed)){
            std::cerr << "Warning (" << filePath << ":" << lineNumber
                      << "): invalid integer for '" << key << "', skipping.\n";
            continue;
        }

        if(key == "DAY" && parsed >= 1){
            day = parsed;
        }else if(key == "SCORE"){
            score = parsed;
        }else if(key == "MISTAKES" && parsed >= 0){
            mistakes = parsed;
        }else if(key == "TRAVELER_INDEX" && parsed >= 0){
            currentTravelerIndex = static_cast<std::size_t>(parsed);
        }
    }

    return true;
}

bool Game::saveProgressToFile(const std::string& filePath) const{
    std::ofstream file(filePath);
    if(!file.is_open()){
        std::cerr << "Warning: could not save progress to '" << filePath << "'.\n";
        return false;
    }

    file << "DAY=" << day << "\n"
         << "SCORE=" << score << "\n"
         << "MISTAKES=" << mistakes << "\n"
         << "TRAVELER_INDEX=" << currentTravelerIndex << "\n";
    return true;
}

bool Game::initialize(){
    rules.loadFromFile(rulesFilePath);
    loadTravelersFromFile(travelersFilePath);
    loadProgressFromFile(saveFilePath);

    if(!travelers.empty() && currentTravelerIndex >= travelers.size()){
        currentTravelerIndex = 0;
    }
    if(mistakes > rules.getMaxMistakes()){
        resetProgress();
    }
    return true;
}

void Game::reloadData(){
    std::cout << "\nReloading external data files...\n";
    rules.loadFromFile(rulesFilePath);
    loadTravelersFromFile(travelersFilePath);

    if(travelers.empty()){
        currentTravelerIndex = 0;
    }else if(currentTravelerIndex >= travelers.size()){
        currentTravelerIndex = travelers.size() - 1;
    }

    std::cout << "Reload complete. Travelers loaded: " << travelers.size() << "\n";
}

void Game::renderHud() const{
    std::cout << "\n========================================\n"
              << "BORDERLINE | Day: " << day
              << " | Score: " << score
              << " | Mistakes: " << mistakes << "/" << rules.getMaxMistakes()
              << " | Queue: " << (travelers.empty() ? 0 : currentTravelerIndex + 1)
              << "/" << travelers.size() << "\n";
    rules.displayRules();
    std::cout << "----------------------------------------\n";
}

void Game::handleDecision(bool playerApproved){
    if(travelers.empty() || currentTravelerIndex >= travelers.size()){
        return;
    }

    const Traveler& current = travelers[currentTravelerIndex];
    EvaluationResult result = rules.evaluate(current);

    if(playerApproved == result.shouldApprove){
        score += rules.getRewardPoints();
        std::cout << "Correct! +" << rules.getRewardPoints() << " pts (" << result.reason << ")\n";
    }else{
        score -= rules.getPenaltyPoints();
        ++mistakes;
        std::cout << "Mistake! -" << rules.getPenaltyPoints() << " pts (" << result.reason << ")\n";
    }

    ++currentTravelerIndex;
    saveProgressToFile(saveFilePath);
}

void Game::run(){
    while (true){
        if(mistakes >= rules.getMaxMistakes()){
            std::cout << "\n=== SHIFT FAILED: Too many mistakes (" << mistakes
                      << "/" << rules.getMaxMistakes() << ") ===\n";
            resetProgress();
            saveProgressToFile(saveFilePath);
            break;
        }

        if(travelers.empty() || currentTravelerIndex >= travelers.size()){
            std::cout << "\n=== SHIFT COMPLETE! Final Score: " << score << " ===\n";
            ++day;
            currentTravelerIndex = 0;
            saveProgressToFile(saveFilePath);
            break;
        }

        renderHud();
        travelers[currentTravelerIndex].showDocuments();

        std::cout << "\nDecision: [A] Approve  [D] Deny  [R] Reload files  [Q] Quit\n> ";
        std::string input;
        if(!std::getline(std::cin, input)){
            break;
        }

        std::string cmd = toUpper(trim(input));
        if(cmd == "A"){
            handleDecision(true);
        }else if(cmd == "D"){
            handleDecision(false);
        }else if(cmd == "R"){
            reloadData();
        }else if(cmd == "Q"){
            saveProgressToFile(saveFilePath);
            std::cout << "Progress saved to '" << saveFilePath << "'. Goodbye!\n";
            break;
        }else{
            std::cout << "Invalid command. Use A, D, R, or Q.\n";
        }
    }
}

int Game::getDay() const{
    return day;
}

int Game::getScore() const{
    return score;
}

int Game::getMistakes() const{
    return mistakes;
}