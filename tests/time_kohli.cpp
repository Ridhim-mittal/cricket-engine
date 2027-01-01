#include "../src/table.h"
#include "../src/filter.h"
#include "../src/join.h"

struct Answer {
    int64_t runs = 0, balls = 0;
};

Answer addUp(const Table& table, const Rows& rows) {
    Answer a;
    for (uint32_t r : rows) {
        a.runs += table.batterRuns[r];
        if (!table.isWide[r]) a.balls++;
    }
    return a;
}

Answer kohliInDeath(const Table& table) {
    int kohli = table.findPlayer("V Kohli");

    Rows rows = allRows(table.size());
    rows = filterBetween(table.batter, rows, kohli, kohli);
    rows = filterBetween(table.over, rows, 15, 19);
    rows = filterBetween(table.isSuperOver, rows, 0, 0);
    return addUp(table, rows);
}

Answer kohliVsLeftArmSpin(const Table& table, const PlayerInfo& info) {
    int kohli = table.findPlayer("V Kohli");
    int orthodox = info.styles.find("slow left arm orthodox");
    int wrist = info.styles.find("left arm wrist spin");

    vector<bool> leftArmSpinner(table.playerNames.size(), false);
    for (size_t p = 0; p < leftArmSpinner.size(); p++) {
        int s = info.styleOf[p];
        if (s == orthodox || s == wrist) leftArmSpinner[p] = true;
    }

    Rows rows = allRows(table.size());
    rows = filterBetween(table.batter, rows, kohli, kohli);
    rows = filterBetween(table.isSuperOver, rows, 0, 0);
    rows = filterIn(table.bowler, rows, leftArmSpinner);
    return addUp(table, rows);
}

// Runs the query once to warm up, then 21 times, and prints the median
template <typename Query>
void timeQuery(const string& name, Query query) {
    Answer answer = query();
    vector<double> times;
    for (int i = 0; i < 21; i++) {
        auto start = chrono::steady_clock::now();
        answer = query();
        auto end = chrono::steady_clock::now();
        times.push_back(chrono::duration<double, milli>(end - start).count());
    }
    sort(times.begin(), times.end());
    cout << left << setw(26) << name << fixed << setprecision(3)
         << times[10] << " ms   (" << answer.runs << " off " << answer.balls << ")\n";
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        cout << "Usage: time_kohli <table file> <players.csv>\n";
        return 1;
    }
    Table table;
    table.load(argv[1]);
    PlayerInfo info = joinPlayers(table, readPlayers(argv[2]));

    cout << "My engine, " << table.size() << " balls\n";
    timeQuery("Kohli in overs 16-20", [&] { return kohliInDeath(table); });
    timeQuery("Kohli vs left-arm spin", [&] { return kohliVsLeftArmSpin(table, info); });
}