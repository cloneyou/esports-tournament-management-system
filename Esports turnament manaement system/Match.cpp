#include "match.h"
#include <iostream>
#include <iomanip>
using namespace std;

// Implemented by: [Coder Name - ID]

Match::Match() {                    // default constructor
    matchID = "";
    team1ID = "";
    team2ID = "";
    winningTeamID = "Pending";       // no winner yet
    matchStatus = "Scheduled";
}

Match::Match(string mID, string t1, string t2) {   // reuses scheduleMatch() to avoid repeating code
    scheduleMatch(mID, t1, t2);
}

void Match::scheduleMatch(string mID, string t1, string t2) {
    matchID = mID;
    team1ID = t1;
    team2ID = t2;
    winningTeamID = "Pending";
    matchStatus = "Scheduled";
}

void Match::recordScore(string winnerID) {
    if (matchStatus == "Scheduled") {                       // only while still unplayed
        if (winnerID == team1ID || winnerID == team2ID) {   // must be one of the 2 teams
            winningTeamID = winnerID;
            matchStatus = "Completed";
        }
    }
}

string Match::declareWinner() const {
    if (matchStatus == "Completed") {
        return winningTeamID;
    }
    return "Pending";              // match not finished yet
}

string Match::getMatchStatus() const {
    return matchStatus;
}

void Match::displayMatchDetails() const {        // prints one aligned row
    cout << left
        << setw(8) << matchID
        << setw(10) << team1ID
        << setw(10) << team2ID
        << setw(14) << matchStatus
        << setw(10) << winningTeamID << endl;
}

string Match::getMatchID() const {
    return matchID;
}

string Match::getTeam1ID() const {
    return team1ID;
}

string Match::getTeam2ID() const {
    return team2ID;
}