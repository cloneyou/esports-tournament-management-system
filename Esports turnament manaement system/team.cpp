#include <iostream>
#include "team.h"
using namespace std;

Team::Team() {           // default constructor
	teamID = "";
	name = "";
	gameCategory = "";
	totalScore = 0;
}
Team::Team(string id, string n, string category) {  // new team always starts at score 0
	teamID = id;
	name = n;
	gameCategory = category;
	totalScore = 0;
}
string Team::getTeamID() const {
	return teamID;
}
string Team::getName() const {
	return name;
}
string Team::getGameCategory() const {
	return gameCategory;
}
int Team::getTotalScore() const {
	return totalScore;
}

void Team::setTotalScore(int score) {    // overwrites the score directly
	totalScore = score;
}


void Team::updateTotalScore(int points) {  // adds points after a match win
	totalScore += points;
}
void Team::displayDetails() const {          // prints full details on separate lines (used for single-team search)
	cout << "Team ID: " << teamID << endl;
	cout << "Team Name: " << name << endl;
	cout << "Game Category: " << gameCategory << endl;
	cout << "Total Score: " << totalScore << endl;
}