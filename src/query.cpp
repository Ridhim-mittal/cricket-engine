#include "table.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: query <table file>\n";
        return 1;
    }

    Table table;
    auto start = chrono::steady_clock::now();
    try {
        table.load(argv[1]);
    } catch (const exception& e) {
        cout << e.what() << "\n";
        return 1;
    }
    auto end = chrono::steady_clock::now();

    double ms = chrono::duration<double, milli>(end - start).count();
    cout << "loaded " << table.size() << " balls in " << ms << " ms\n";

    int kohli = table.findPlayer("V Kohli");
    if (kohli == -1) {
        cout << "V Kohli not found\n";
        return 1;
    }

    int64_t runs = 0, faced = 0;
    for (size_t i = 0; i < table.size(); i++) {
        if (table.batter[i] != kohli) continue;
        if (table.over[i] < 15 || table.over[i] > 19) continue;
        if (table.isSuperOver[i]) continue;

        runs += table.batterRuns[i];
        if (!table.isWide[i]) faced++;
    }
    cout << "V Kohli in overs 16-20: " << runs << " off " << faced;
    if (faced > 0) cout << ", SR " << 100.0 * runs / faced;
    cout << "\n";

    int bumrah = table.findPlayer("JJ Bumrah");
    if (bumrah == -1) {
        cout << "JJ Bumrah not found\n";
        return 1;
    }

    vector<bool> countsForBowler(table.wicketKinds.size(), false);
    for (string kind : {"bowled", "caught", "caught and bowled",
                        "lbw", "stumped", "hit wicket"}) {
        int k = table.wicketKinds.find(kind);
        if (k != -1) countsForBowler[k] = true;
    }

    int64_t wickets = 0;
    for (size_t i = 0; i < table.size(); i++) {
        if (table.bowler[i] != bumrah) continue;
        if (table.over[i] < 15 || table.over[i] > 19) continue;
        if (table.isSuperOver[i]) continue;

        if (countsForBowler[table.wicketKind[i]]) wickets++;
    }
    cout << "JJ Bumrah wickets in overs 16-20: " << wickets << "\n";
}
