#pragma once

#include "aggregate.h"
#include "join.h"

inline void printMissing(const string& title, const string& ballsLabel,
                         const Table& table, vector<uint32_t> players,
                         const vector<int64_t>& balls) {
    sort(players.begin(), players.end(), [&](uint32_t a, uint32_t b) {
        if (balls[a] == balls[b]) return a < b;
        return balls[a] > balls[b];
    });

    int64_t total = 0;
    for (uint32_t p : players) total += balls[p];

    cout << "\n=== " << title << " (" << players.size() << " players, "
         << total << " balls, " << fixed << setprecision(2)
         << 100.0 * total / table.size() << "%) ===\n";
    cout << left << setw(26) << "Player" << setw(12) << "ID"
         << right << setw(8) << ballsLabel << "\n";
    cout << string(46, '-') << "\n";
    for (uint32_t p : players) {
        cout << left << setw(26) << table.playerNames[p]
             << setw(12) << table.players.decode(p)
             << right << setw(8) << balls[p] << "\n";
    }
    cout << defaultfloat << setprecision(6);
}

inline void checkPlayers(const Table& table, const PlayerInfo& info,
                         const vector<PlayerRow>& rows) {
    unordered_set<string> inCsv;
    for (const auto& row : rows) inCsv.insert(row.id);

    size_t n = table.playerNames.size();
    Rows everyBall = allRows(table.size());
    vector<int64_t> faced = groupCount(table.batter, everyBall, n);
    vector<int64_t> bowled = groupCount(table.bowler, everyBall, n);

    vector<int64_t> both(n, 0);
    vector<uint32_t> notInCsv, noHand, noStyle;
    for (size_t p = 1; p < n; p++) {
        both[p] = faced[p] + bowled[p];
        if (!inCsv.count(table.players.decode(p))) {
            notInCsv.push_back(p);
            continue;
        }
        if (faced[p] > 0 && info.handOf[p] == 0) noHand.push_back(p);
        if (bowled[p] > 0 && info.styleOf[p] == 0) noStyle.push_back(p);
    }

    printMissing("NOT IN THE CSV", "Balls", table, notInCsv, both);
    printMissing("IN CSV, NO BATTING HAND", "Faced", table, noHand, faced);
    printMissing("IN CSV, NO BOWLING STYLE", "Bowled", table, noStyle, bowled);
}