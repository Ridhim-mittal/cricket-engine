#include "table.h"
#include "filter.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: query <table file>\n";
        return 1;
    }

    Table table;
    table.load(argv[1]);

   
    int kohli = table.findPlayer("V Kohli");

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
}