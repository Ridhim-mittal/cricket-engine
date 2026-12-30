#include "table.h"
#include "filter.h"
#include "aggregate.h"
#include "sort.h"
#include "join.h"


int main(int argc, char* argv[])
{
    if (argc < 2) {
        cout << "Usage: query <table file>\n";
        return 1;
    }

    Table table;
    table.load(argv[1]);

   
   


vector<PlayerRow> playerRows = readPlayers("C:/cricket-data/players.csv");
PlayerInfo info = joinPlayers(table, playerRows);

{
    int batter = table.findPlayer("RG Sharma");
    int orthodox = info.styles.find("slow left arm orthodox");
    int wrist = info.styles.find("left arm wrist spin");

    size_t n = table.playerNames.size();
    vector<bool> leftArmSpinner(n, false);
    for (size_t p = 0; p < n; p++) {
        int s = info.styleOf[p];
        if (s == orthodox || s == wrist) leftArmSpinner[p] = true;
    }

    Rows rows = allRows(table.size());
    rows = filterBetween(table.batter, rows, batter, batter);
    rows = filterBetween(table.isSuperOver, rows, 0, 0);
    rows = filterIn(table.bowler, rows, leftArmSpinner);
    Rows faced = filterBetween(table.isWide, rows, 0, 0);

    vector<int64_t> runs = groupSum(table.bowler, table.batterRuns, rows, n);
    vector<int64_t> balls = groupCount(table.bowler, faced, n);

    int64_t totalRuns = 0, totalBalls = 0;
    vector<double> score(n, 0);
    vector<uint32_t> bowlers;
    for (size_t p = 0; p < n; p++) {
        totalRuns += runs[p];
        totalBalls += balls[p];
        if (balls[p] > 0) {
            score[p] = balls[p];
            bowlers.push_back(p);
        }
    }

    cout << "\nRohit sharma vs left-arm spin: " << totalRuns << " off " << totalBalls;
   
    cout << "\n\nMost balls faced against:\n";
    for (uint32_t p : topN(score, bowlers, 10, true)) {
        cout << table.playerNames[p] << "  " << info.styles.decode(info.styleOf[p]) << " " << runs[p] << " off " << balls[p] << "\n";
    }
}




    

}