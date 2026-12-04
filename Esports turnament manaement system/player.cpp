#include "player.h"
#include <iomanip>
#include <iostream>
using namespace std;

// Implemented by: [Coder Name - ID]

Player::Player() {
    playerID = "";
    name = "";
    teamID = "";
    gamesCategory = "";
    matchesWon = 0;
    matchesLost = 0;
}

Player::Player(string id, string n, string tID, string category) {
    playerID = id;
    name = n;
    teamID = tID;
    gamesCategory = category;
    matchesWon = 0;
    matchesLost = 0;
}

string Player::getPlayerID() const {
    return playerID;
}

string Player::getName() const {
    return name;
}

string Player::getTeamID() const {
    return teamID;
}

string Player::getgamesCategory() const {
    return gamesCategory;
}

void Player::addWin() {
    ++matchesWon;
}

void Player::addLoss() {
    ++matchesLost;
}

void Player::displayPlayerDetails() const {
    cout << left
        << setw(10) << playerID
        << setw(20) << name
        << setw(10) << teamID
        << setw(16) << gamesCategory
        << setw(8) << matchesWon
        << setw(8) << matchesLost << endl;
}
