#pragma once
#define TEAM_H
#include <string>
using namespace std;

// Represents a team registered into the tournament
class Team {
private:
    string teamID, name, gameCategory;
    int totalScore;                     // running score from match wins

public:
    Team();                                     // default constructor
    Team(string id, string n, string category); // registers a new team, score starts at 0
    string getTeamID() const;
    string getName() const;
    string getGameCategory() const;
    int getTotalScore() const;                  // get current score
    void setTotalScore(int score), updateTotalScore(int points);
    void displayDetails() const;
    // setTotalScore = overwrite score, updateTotalScore = add points, displayDetails = print full info
};