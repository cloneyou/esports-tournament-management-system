#pragma once
#define PLAYER_H
#include <string>
using namespace std;

// Represents one competitor registered under a team
class Player {
private:
	string playerID, name, teamID, gamesCategory;  // gamesCategory = inherited from the player's team
	int matchesWon, matchesLost;                    // win/loss tally

public:
	Player();                                              // default constructor
	Player(string id, string n, string tID, string category); // registers a new player
	string getPlayerID() const;
	string getName() const;
	string getTeamID() const;
	string getgamesCategory() const;
	void addWin(), addLoss();
	void displayPlayerDetails() const;                     // print one row
};