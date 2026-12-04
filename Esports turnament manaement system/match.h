#pragma once
#ifndef MATCH_H
#define MATCH_H

#include <string>
#include <iomanip>
using namespace std;

class Match {                                              // one fixture between two teams
private:
    string matchID, team1ID, team2ID, winningTeamID, matchStatus; // winingTeamID = winner's ID, matchStatus = Scheduled/Completed

public:
    Match();                                              // default constructor
    Match(string mID, string t1, string t2);              // build + schedule in one go
    void scheduleMatch(string mID, string t1, string t2); // set up the match
    void recordScore(string winnerID);                    // save the winner
    string declareWinner() const;                         // winner ID, or "Pending"
    string getMatchStatus() const;                        // "Scheduled" or "Completed"
    void displayMatchDetails() const;                      // print one table row
    string getMatchID() const;                            // get match ID
    string getTeam1ID() const;                            // get team 1 ID
    string getTeam2ID() const;                            // get team 2 ID
};

#endif