
#include "../src/table.h"
#include "../src/filter.h"
#include "../src/aggregate.h"
#include "../src/sort.h"
#include "../src/join.h"

// One question per line, separated by tabs. "-" means "no condition".
// group  batter  bowler  battingTeam  bowlingTeam  overLo  overHi
// dateLo  dateHi  hand  style
vector<string> splitTabs(string line) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    vector<string> parts;
    string part;
    stringstream ss(line);
    while (getline(ss, part, '\t')) parts.push_back(part);
    return parts;
}

Rows filterEqual(const vector<uint16_t>& col, const Rows& rows,
                 const Dictionary& names, const string& wanted) {
    if (wanted == "-") return rows;
    int code = names.find(wanted);
    return filterBetween(col, rows, code, code);
}

Rows filterByPlayer(const vector<uint16_t>& col, const Rows& rows,
                    const vector<uint16_t>& valueOf, const Dictionary& names,
                    const string& wanted) {
    if (wanted == "-") return rows;
    int code = names.find(wanted);
    vector<bool> allowed(valueOf.size(), false);
    for (size_t p = 0; p < valueOf.size(); p++) allowed[p] = (valueOf[p] == code);
    return filterIn(col, rows, allowed);
}

int main(int argc, char* argv[]) {
    if (argc < 4) {
        cout << "Usage: answer_questions <table file> <players.csv> <questions file>\n";
        return 1;
    }

    Table table;
    table.load(argv[1]);
    PlayerInfo info = joinPlayers(table, readPlayers(argv[2]));

    vector<bool> countsForBowler(table.wicketKinds.size(), false);
    for (string kind : {"bowled", "caught", "caught and bowled",
                        "lbw", "stumped", "hit wicket"}) {
        int k = table.wicketKinds.find(kind);
        if (k != -1) countsForBowler[k] = true;
    }

    vector<uint16_t> oneGroup(table.size(), 0);

    ifstream file(argv[3]);
    string line;
    while (getline(file, line)) {
        vector<string> q = splitTabs(line);
        if (q.size() != 11) {
            cout << "bad question\n";
            continue;
        }

        // WHERE
        Rows rows = allRows(table.size());
        rows = filterBetween(table.isSuperOver, rows, 0, 0);
        rows = filterEqual(table.batter, rows, table.players, q[1]);
        rows = filterEqual(table.bowler, rows, table.players, q[2]);
        rows = filterEqual(table.battingTeam, rows, table.teams, q[3]);
        rows = filterEqual(table.bowlingTeam, rows, table.teams, q[4]);
        if (q[5] != "-") rows = filterBetween(table.over, rows, stoi(q[5]), stoi(q[6]));
        if (q[7] != "-") {
            vector<bool> allowed(table.matchDate.size(), false);
            for (size_t m = 0; m < allowed.size(); m++) {
                allowed[m] = table.matchDate[m] >= stoul(q[7]) &&
                             table.matchDate[m] <= stoul(q[8]);
            }
            rows = filterIn(table.matchId, rows, allowed);
        }
        rows = filterByPlayer(table.batter, rows, info.handOf, info.hands, q[9]);
        rows = filterByPlayer(table.bowler, rows, info.styleOf, info.styles, q[10]);

        // GROUP BY
        const vector<uint16_t>* key = &oneGroup;
        size_t groups = 1;
        if (q[0] == "batter") { key = &table.batter; groups = table.playerNames.size(); }
        if (q[0] == "bowler") { key = &table.bowler; groups = table.playerNames.size(); }
        if (q[0] == "team") { key = &table.battingTeam; groups = table.teams.size(); }

        Rows faced = filterBetween(table.isWide, rows, 0, 0);
        Rows legal = filterBetween(table.isNoBall, faced, 0, 0);
        Rows wicketRows = filterIn(table.wicketKind, rows, countsForBowler);

        auto count = groupCount(*key, rows, groups);
        auto runs = groupSum(*key, table.batterRuns, rows, groups);
        auto conceded = groupSum(*key, table.bowlerRuns, rows, groups);
        auto facedCount = groupCount(*key, faced, groups);
        auto legalCount = groupCount(*key, legal, groups);
        auto wickets = groupCount(*key, wicketRows, groups);

        map<string, string> answers;
        vector<uint32_t> used;
        vector<double> score(groups, 0);
        for (size_t g = 0; g < groups; g++) {
            if (count[g] == 0) continue;
            used.push_back(g);
            score[g] = runs[g];

            string name = "all";
            if (q[0] == "batter" || q[0] == "bowler") name = table.players.decode(g);
            if (q[0] == "team") name = table.teams.decode(g);

            stringstream out;
            out << count[g] << "," << runs[g] << "," << conceded[g] << ","
                << facedCount[g] << "," << legalCount[g] << "," << wickets[g];
            answers[name] = out.str();
        }

        // ORDER BY runs DESC LIMIT 5
        cout << "top";
        for (uint32_t g : topN(score, used, 5, true)) cout << " " << runs[g];
        for (const auto& a : answers) cout << "|" << a.first << "=" << a.second;
        cout << "\n";
    }
}