// ============================================================================
// File: Main.cpp
// Project: Esports Tournament Management System
// Description: Contains program flow control, user input validation helpers,
// entity search algorithms, feature management functions, and the main menu loop.
// ============================================================================

#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>   // isdigit() - checks if a character is a digit, used in readInt() to validate menu input
#include <cstdlib>  // rand(), system() - random ID generation, and clearing the screen between menus
#include <ctime>    // time() - gives the current time, used to seed rand() so IDs differ each run
#include <limits>
#include "team.h"
#include "player.h"
#include "match.h"
using namespace std;

// ---------- System Constants ----------
const int MAX_TEAMS = 10;
const int MAX_PLAYERS = 50;
const int MAX_MATCHES = 30;
const int MAX_PLAYERS_PER_TEAM = 5;
const int POINTS_PER_WIN = 3;

// ---------- Game Categories Configuration ----------
const int MAX_CATEGORIES = 20;
int categoryCount = 8;                       // how many categories are currently in use
string gameCategories[MAX_CATEGORIES] = {    // fixed menu - picking from it avoids typos like "fps" vs "FPS"
    "MOBA", "FPS", "Battle Royale", "Fighting", "Sports Sim",
    "Valorant", "Counter-Strike 2", "DOTA"
};

// ============================================================================
// INPUT VALIDATION & HELPER FUNCTIONS
// ============================================================================

string trim(const string& s) {                       // removes leading/trailing spaces
    size_t first = s.find_first_not_of(" \t\r\n");
    size_t last = s.find_last_not_of(" \t\r\n");
    if (first == string::npos) return "";             // string was all whitespace
    return s.substr(first, last - first + 1);
}

// Reads a whole number strictly - rejects "001", "00", letters, etc.
int readInt(const string& prompt) {
    string input;
    while (true) {
        cout << prompt;
        if (!getline(cin, input)) {
            cout << "\nInput ended. Exiting.\n";
            exit(EXIT_SUCCESS);
        }
        input = trim(input);

        bool valid = !input.empty();
        for (size_t i = 0; i < input.size(); i++) {
            if (!isdigit(static_cast<unsigned char>(input[i]))) {  // reject any non-digit character
                valid = false;
                break;
            }
        }

        if (valid && input[0] == '0' && input.size() > 1) {  // reject leading zero (e.g. "00", "001")
            valid = false;                                   // a lone "0" is still fine, for Exit
        }

        if (!valid) {
            cout << "Invalid input. Please enter a whole number (no leading zeros).\n";
            continue;
        }

        int result = 0;
        for (size_t i = 0; i < input.size(); i++) {   // build the number digit by digit, e.g. "123" -> 1,12,123
            int digit = input[i] - '0';
            if (result > (numeric_limits<int>::max() - digit) / 10) {
                valid = false;
                break;
            }
            result = result * 10 + digit;
        }
        if (!valid) {
            cout << "Invalid input. The number is too large.\n";
            continue;
        }
        return result;
    }
}

string readLine(const string& prompt) {   // reads one line of text (keeps spaces, e.g. "Battle Royale")
    string s;
    cout << prompt;
    if (!getline(cin, s)) {
        cout << "\nInput ended. Exiting.\n";
        exit(EXIT_SUCCESS);
    }
    return trim(s);
}

string readRequiredLine(const string& prompt, const string& errorMessage) {  // re-asks until non-empty
    string value;
    do {
        value = readLine(prompt);
        if (value.empty()) {
            cout << errorMessage << "\n";
        }
    } while (value.empty());
    return value;
}

// ============================================================================
// SEARCH & LOOKUP FUNCTIONS (Using standard index loops)
// ============================================================================

Team* findTeamByID(Team arr[], int count, const string& id) {   // linear search, returns pointer or nullptr
    for (int i = 0; i < count; i++) {
        if (arr[i].getTeamID() == id) {
            return &arr[i];
        }
    }
    return nullptr;
}

Player* findPlayerByID(Player arr[], int count, const string& id) {
    for (int i = 0; i < count; i++) {
        if (arr[i].getPlayerID() == id) {
            return &arr[i];
        }
    }
    return nullptr;
}

Match* findMatchByID(Match arr[], int count, const string& id) {
    for (int i = 0; i < count; i++) {
        if (arr[i].getMatchID() == id) {
            return &arr[i];
        }
    }
    return nullptr;
}

int countPlayersInTeam(Player arr[], int count, const string& teamID) {  // used to enforce the per-team player limit
    int total = 0;
    for (int i = 0; i < count; i++) {
        if (arr[i].getTeamID() == teamID) {
            total++;
        }
    }
    return total;
}

// ============================================================================
// AUTOMATIC ID GENERATORS
// ============================================================================

string makeRandomID(int numLetters, int numDigits) {   // e.g. makeRandomID(2,3) -> "AB123"
    string id = "";
    for (int i = 0; i < numLetters; i++) {
        id += static_cast<char>('A' + rand() % 26);    // random uppercase letter
    }
    for (int i = 0; i < numDigits; i++) {
        id += static_cast<char>('0' + rand() % 10);    // random digit
    }
    return id;
}

string generateTeamID(Team teams[], int teamCount) {   // 2 letters + 3 digits, e.g. "AB123"
    string id;
    do {
        id = makeRandomID(2, 3);
    } while (findTeamByID(teams, teamCount, id) != nullptr); // keep retrying until unique
    return id;
}

string generatePlayerID(Player players[], int playerCount) {  // 3 letters + 5 digits, e.g. "ABC12345"
    string id;
    do {
        id = makeRandomID(3, 5);
    } while (findPlayerByID(players, playerCount, id) != nullptr);
    return id;
}

string generateMatchID(Match matches[], int matchCount) {   // 1 letter + 2 digits, e.g. "A12"
    string id;
    do {
        id = makeRandomID(1, 2);
    } while (findMatchByID(matches, matchCount, id) != nullptr);
    return id;
}

// Shows the category menu; last option lets the user add a brand-new category
string chooseGameCategory() {
    cout << "\nAvailable Game Categories:\n";
    for (int i = 0; i < categoryCount; i++) {
        cout << "  " << (i + 1) << ". " << gameCategories[i] << "\n";
    }
    int otherOption = categoryCount + 1;
    cout << "  " << otherOption << ". Other (add a new category)\n";

    int choice;
    do {
        choice = readInt("Choose a category: ");
        if (choice < 1 || choice > otherOption) {
            cout << "Invalid choice.\n";
        }
    } while (choice < 1 || choice > otherOption);

    if (choice != otherOption) {
        return gameCategories[choice - 1];
    }

    if (categoryCount >= MAX_CATEGORIES) {          // list full, fall back instead of overflowing
        cout << "Category list is full; using default.\n";
        return gameCategories[MAX_CATEGORIES - 1];
    }
    string newCategory = readRequiredLine("Enter new category name: ", "Name cannot be empty.");
    for (int i = 0; i < categoryCount; i++) {       // avoid adding an exact duplicate
        if (gameCategories[i] == newCategory) return newCategory;
    }
    gameCategories[categoryCount] = newCategory;    // append the new category for future use
    categoryCount++;
    return newCategory;
}

// ============================================================================
// TABLE HEADER PRINTER HELPERS (Stream-formatted)
// ============================================================================
// Column widths here match the widths used when each row is printed below.

void printTeamTableHeader() {
    cout << "\n" << left
        << setw(8) << "ID"
        << setw(16) << "Name"
        << setw(16) << "Game"
        << "Score" << "\n";
}

void printPlayerTableHeader() {
    cout << "\n" << left
        << setw(10) << "ID"
        << setw(20) << "Name"
        << setw(10) << "Team"
        << setw(16) << "Game"
        << setw(8) << "Wins"
        << setw(8) << "Losses" << "\n";
}

void printMatchTableHeader() {
    cout << "\n" << left
        << setw(8) << "MatchID"
        << setw(10) << "Team1"
        << setw(10) << "Team2"
        << setw(14) << "Status"
        << "Winner" << "\n";
}

// ============================================================================
// CORE FEATURE FUNCTIONS: TEAMS
// ============================================================================

void registerTeam(Team teams[], int& teamCount) {
    if (teamCount >= MAX_TEAMS) {
        cout << "Cannot add more teams (limit reached).\n";
        return;
    }
    string name = readRequiredLine("Enter Team Name: ", "Team name cannot be empty.");
    string category = chooseGameCategory();

    string id = generateTeamID(teams, teamCount);   // auto-generated, never typed by the user
    teams[teamCount] = Team(id, name, category);
    teamCount++;
    cout << "Team registered successfully. Team ID: " << id << "\n";
}

void displayTeams(Team teams[], int teamCount) {
    if (teamCount == 0) {
        cout << "No teams registered.\n";
        return;
    }
    printTeamTableHeader();
    for (int i = 0; i < teamCount; i++) {
        cout << left
            << setw(8) << teams[i].getTeamID()
            << setw(16) << teams[i].getName()
            << setw(16) << teams[i].getGameCategory()
            << teams[i].getTotalScore() << "\n";
    }
}

void searchTeam(Team teams[], int teamCount) {
    if (teamCount == 0) {
        cout << "No teams registered.\n";
        return;
    }
    displayTeams(teams, teamCount);          // shown first so the user can see which ID to type
    string id = readLine("Enter Team ID to search: ");
    Team* result = findTeamByID(teams, teamCount, id);
    if (result != nullptr) {
        result->displayDetails();
    }
    else {
        cout << "Team not found.\n";
    }
}

void showLeaderboard(Team teams[], int teamCount) {
    if (teamCount == 0) {
        cout << "No teams registered.\n";
        return;
    }

    Team sortedTeams[MAX_TEAMS];               // copy array, so the original order is kept untouched
    for (int i = 0; i < teamCount; i++) {
        sortedTeams[i] = teams[i];
    }

    // Bubble sort: highest score first
    for (int i = 0; i < teamCount - 1; i++) {
        for (int j = 0; j < teamCount - 1 - i; j++) {
            if (sortedTeams[j].getTotalScore() < sortedTeams[j + 1].getTotalScore()) {
                Team temp = sortedTeams[j];
                sortedTeams[j] = sortedTeams[j + 1];
                sortedTeams[j + 1] = temp;
            }
        }
    }

    cout << "\n--- Tournament Leaderboard ---\n";
    for (int i = 0; i < teamCount; i++) {
        cout << left << setw(4) << (i + 1) << "."
            << setw(16) << sortedTeams[i].getName()
            << setw(8) << ("(" + sortedTeams[i].getTeamID() + ")")
            << sortedTeams[i].getTotalScore() << " pts\n";
    }
}

// ============================================================================
// CORE FEATURE FUNCTIONS: PLAYERS
// ============================================================================

void registerPlayer(Player players[], int& playerCount, Team teams[], int teamCount) {
    if (playerCount >= MAX_PLAYERS) {
        cout << "Player limit reached.\n";
        return;
    }
    string name = readRequiredLine("Enter Player Name: ", "Player name cannot be empty.");

    cout << "\nAvailable Teams to Join:\n";
    displayTeams(teams, teamCount);
    string teamID = readLine("Enter Team ID to join: ");

    Team* team = findTeamByID(teams, teamCount, teamID);
    if (team == nullptr) {
        cout << "Team not found. Please register the team first.\n";
        return;
    }
    if (countPlayersInTeam(players, playerCount, teamID) >= MAX_PLAYERS_PER_TEAM) {
        cout << "Team is full (max " << MAX_PLAYERS_PER_TEAM << " players allowed).\n";
        return;
    }

    string id = generatePlayerID(players, playerCount);
    players[playerCount] = Player(id, name, teamID, team->getGameCategory()); // category copied from the team
    playerCount++;
    cout << "Player registered to team " << team->getName() << ". Player ID: " << id << "\n";
}

void displayPlayers(Player players[], int playerCount) {
    if (playerCount == 0) {
        cout << "No players registered.\n";
        return;
    }
    printPlayerTableHeader();
    for (int i = 0; i < playerCount; i++) {
        players[i].displayPlayerDetails();
    }
}

void searchPlayer(Player players[], int playerCount) {
    string id = readLine("Enter Player ID to search: ");
    Player* result = findPlayerByID(players, playerCount, id);
    if (result != nullptr) {
        printPlayerTableHeader();
        result->displayPlayerDetails();
    }
    else {
        cout << "Player not found.\n";
    }
}

// ============================================================================
// CORE FEATURE FUNCTIONS: MATCHES
// ============================================================================

void scheduleMatch(Match matches[], int& matchCount, Team teams[], int teamCount) {
    if (matchCount >= MAX_MATCHES) {
        cout << "Match limit reached.\n";
        return;
    }
    if (teamCount < 2) {
        cout << "At least 2 teams are required to schedule a match.\n";
        return;
    }

    cout << "\nSelect competing teams:\n";
    displayTeams(teams, teamCount);
    string t1 = readLine("Enter Team 1 ID: ");
    string t2 = readLine("Enter Team 2 ID: ");

    if (t1 == t2) {
        cout << "A team cannot play against itself.\n";
        return;
    }

    Team* team1 = findTeamByID(teams, teamCount, t1);
    Team* team2 = findTeamByID(teams, teamCount, t2);

    if (team1 == nullptr || team2 == nullptr) {
        cout << "One or both team IDs were not found.\n";
        return;
    }
    if (team1->getGameCategory() != team2->getGameCategory()) {  // both teams must play the same game
        cout << "Match error: Teams must belong to the same game category ("
            << team1->getGameCategory() << " vs " << team2->getGameCategory() << ").\n";
        return;
    }

    string id = generateMatchID(matches, matchCount);
    matches[matchCount] = Match(id, t1, t2);
    matchCount++;
    cout << "Match scheduled successfully. Match ID: " << id << "\n";
}

void displayMatches(Match matches[], int matchCount) {
    if (matchCount == 0) {
        cout << "No matches scheduled.\n";
        return;
    }
    printMatchTableHeader();
    for (int i = 0; i < matchCount; i++) {
        matches[i].displayMatchDetails();
    }
}

void recordMatchResult(Match matches[], int matchCount, Team teams[], int teamCount,
    Player players[], int playerCount) {
    if (matchCount == 0) {
        cout << "No matches scheduled.\n";
        return;
    }

    displayMatches(matches, matchCount);
    string mID = readLine("Enter Match ID to record result: ");
    Match* match = findMatchByID(matches, matchCount, mID);

    if (match == nullptr) {
        cout << "Match not found.\n";
        return;
    }
    if (match->getMatchStatus() != "Scheduled") {
        cout << "This match has already been completed.\n";
        return;
    }

    cout << "Active Match: " << match->getTeam1ID() << " vs " << match->getTeam2ID() << endl;
    string winnerID = readLine("Enter winning Team ID: ");

    if (winnerID != match->getTeam1ID() && winnerID != match->getTeam2ID()) {
        cout << "Winner must be one of the two participating teams.\n";
        return;
    }

    string loserID = (winnerID == match->getTeam1ID()) ? match->getTeam2ID() : match->getTeam1ID(); // the other team

    match->recordScore(winnerID);

    Team* winner = findTeamByID(teams, teamCount, winnerID);
    if (winner != nullptr) {
        winner->updateTotalScore(POINTS_PER_WIN);   // award points to the winning team
    }

    for (int i = 0; i < playerCount; i++) {         // update every player's personal win/loss record
        if (players[i].getTeamID() == winnerID) {
            players[i].addWin();
        }
        else if (players[i].getTeamID() == loserID) {
            players[i].addLoss();
        }
    }
    cout << "Result recorded successfully. Team " << winnerID << " awarded +" << POINTS_PER_WIN << " points.\n";
}

// ============================================================================
// BANNER & MENU INTERFACE
// ============================================================================

void showWelcomeBanner() {       // shown once when the program starts
    cout << "\n"
        << "    *********************************************************\n"
        << "    *                                                       *\n"
        << "    *     E  S  P  O  R  T  S     A  R  E  N  A     H  U  B *\n"
        << "    *            Tournament Management Console              *\n"
        << "    *                                                       *\n"
        << "    *        Register  .  Schedule  .  Compete  .  Rank     *\n"
        << "    *                                                       *\n"
        << "    ********************************-------------------------\n";
}

void pauseAndClear() {            // waits for Enter, then clears the screen for a clean menu
    cout << "\nPress Enter to continue...";
    string dummy;
    if (!getline(cin, dummy)) {
        cout << "\nInput ended. Exiting.\n";
        exit(EXIT_SUCCESS);
    }
#ifdef _WIN32
    system("cls");                // Windows console clear
#else
    system("clear");              // Linux/Mac terminal clear
#endif
}

void displayMenu() {              // shown at the top of every loop
    cout << "\n+--------------------------------------------------+\n"
        << "|          ESPORTS TOURNAMENT MANAGEMENT           |\n"
        << "+--------------------------------------------------+\n"
        << " 1. Register Team\n"
        << " 2. Register Player\n"
        << " 3. Schedule Match\n"
        << " 4. Record Match Result\n"
        << " 5. Display Teams\n"
        << " 6. Display Players\n"
        << " 7. Display Matches\n"
        << " 8. Search Team\n"
        << " 9. Search Player\n"
        << "10. Leaderboard\n"
        << " 0. Exit\n";
}

// ============================================================================
// MAIN PROGRAM EXECUTION LOOP
// ============================================================================

int main() {
    srand(static_cast<unsigned int>(time(0))); // seed rand() once, so IDs differ each run

    Team teams[MAX_TEAMS];
    Player players[MAX_PLAYERS];
    Match matches[MAX_MATCHES];

    int teamCount = 0;
    int playerCount = 0;
    int matchCount = 0;
    int choice;

    showWelcomeBanner();

    do {
        displayMenu();
        choice = readInt("Enter choice: ");

        switch (choice) {
        case 1:
            registerTeam(teams, teamCount);
            break;
        case 2:
            registerPlayer(players, playerCount, teams, teamCount);
            break;
        case 3:
            scheduleMatch(matches, matchCount, teams, teamCount);
            break;
        case 4:
            recordMatchResult(matches, matchCount, teams, teamCount, players, playerCount);
            break;
        case 5:
            displayTeams(teams, teamCount);
            break;
        case 6:
            displayPlayers(players, playerCount);
            break;
        case 7:
            displayMatches(matches, matchCount);
            break;
        case 8:
            searchTeam(teams, teamCount);
            break;
        case 9:
            searchPlayer(players, playerCount);
            break;
        case 10:
            showLeaderboard(teams, teamCount);
            break;
        case 0:
            cout << "Exiting system. Goodbye!\n";
            break;
        default:
            cout << "Invalid choice. Please select an option from 0 to 10.\n";
        }

        if (choice != 0) {        // skip the clear on Exit, so "Goodbye!" stays visible
            pauseAndClear();
        }
    } while (choice != 0);

    return 0;
}

/* ============================================================================
   PROGRAM FLOW
   1. main() seeds rand() (so IDs differ each run) and creates 3 empty arrays:
      teams[], players[], matches[] - each with its own *Count variable.
   2. The welcome banner is printed once, then the menu loops (do...while)
      until the user enters 0.
   3. Each menu number calls one feature function:
        1  Register Team    -> asks name + category, auto-generates a Team ID
        2  Register Player   -> asks name + Team ID to join, auto-generates a Player ID
        3  Schedule Match    -> asks two Team IDs, auto-generates a Match ID
        4  Record Match Result -> asks Match ID + winner, updates score + win/loss
        5-7 Display Teams/Players/Matches -> print a table of all records
        8-9 Search Team/Player -> look up one record by ID
        10 Leaderboard       -> ranks teams by score (bubble sort)
        0  Exit              -> ends the do...while loop
   4. Every ID (Team/Player/Match) is generated randomly and checked against
      existing records until a unique one is found - the user never types one.
   5. After any action except Exit, the program waits for Enter then clears
      the screen (pauseAndClear()), so each new menu starts on a clean screen
      without losing the previous result before the user has read it.
   ============================================================================ */