#include "loader.h"
#include "table.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: loader <data folder>\n";
        return 1;
    }

    vector<Ball> balls = readFolder(argv[1]);

    Table table;
    for (const auto& b : balls) table.addBall(b);

    cout << "balls:   " << balls.size() << "\n";
    cout << "table:   " << table.size() << "\n";
    cout << "teams:   " << table.teams.size() << "\n";
    cout << "players: " << table.playerNames.size() - 1 << "\n";
    cout << "bytes per Ball: " << sizeof(Ball) << "\n";
    cout << "matches: " << table.matches.size() << "\n";
    cout << "match dates: " << table.matchDate.size() << "\n";
    cout << "match venues: " << table.matchVenue.size() << "\n";
}