#include "table.h"
#include "filter.h"
#include "aggregate.h"
#include "sort.h"
#include "join.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: query <table file>\n";
        return 1;
    }

    Table table;
    table.load(argv[1]);

   
    int kohli = table.findPlayer("V Kohli");
    int dravid = table.findPlayer("R Dravid");

    Rows rows = allRows(table.size());
    rows = filterBetween(table.batter, rows, kohli, kohli);
    rows = filterBetween(table.over, rows, 15, 19);
    rows = filterBetween(table.isSuperOver, rows, 0, 0);

    int64_t runs = 0, faced = 0;
    for (uint32_t r : rows) {
        runs += table.batterRuns[r];
        if (!table.isWide[r]) faced++;
    }
    cout << "V Kohli in overs 16-20: " << runs << " off " << faced << "\n";

    
    int bumrah = table.findPlayer("JJ Bumrah");

    vector<bool> countsForBowler(table.wicketKinds.size(), false);
    for (string kind : {"bowled", "caught", "caught and bowled",
                        "lbw", "stumped", "hit wicket"}) {
        int k = table.wicketKinds.find(kind);
        if (k != -1) countsForBowler[k] = true;
    }

    rows = allRows(table.size());
    rows = filterBetween(table.bowler, rows, bumrah, bumrah);
    rows = filterBetween(table.over, rows, 15, 19);
    rows = filterBetween(table.isSuperOver, rows, 0, 0);
    rows = filterIn(table.wicketKind, rows, countsForBowler);
    cout << "JJ Bumrah wickets in overs 16-20: " << rows.size() << "\n";


Rows death = filterBetween(table.over, allRows(table.size()), 15, 19);
death = filterBetween(table.isSuperOver, death, 0, 0);
Rows notWide = filterBetween(table.isWide, death, 0, 0);

size_t n = table.playerNames.size();
vector<int64_t> allRuns = groupSum(table.batter, table.batterRuns, death, n);
vector<int64_t> allBalls = groupCount(table.batter, notWide, n);

cout << "Kohli from groups: " << allRuns[kohli] << " off " << allBalls[kohli] << "\n";
cout << "Dravid in death: " << allRuns[dravid] << " ("<< allBalls[dravid] << ")" << "\n";


vector<double> strikeRate(n, 0);
vector<uint32_t> players;
for (size_t p = 0; p < n; p++) {
    if (allBalls[p] >= 250) {                       // HAVING
        strikeRate[p] = 100.0 * allRuns[p] / allBalls[p];
        players.push_back(p);
    }
}

for (uint32_t p : topN(strikeRate, players, 10, true)) {
    cout << table.playerNames[p] << "  " << strikeRate[p]
         << "  (" << allRuns[p] << " off " << allBalls[p] << ")\n";
}



PlayerInfo info = joinPlayers(table, readPlayers("C:/cricket-data/players.csv"));

vector<int64_t> ballsPerStyle(info.styles.size(), 0);
for (size_t i = 0; i < table.size(); i++) {
    ballsPerStyle[info.styleOf[table.bowler[i]]]++;
}
for (int s = 0; s < info.styles.size(); s++) {
    cout << info.styles.decode(s) << ": " << ballsPerStyle[s] << "\n";
}
    

}