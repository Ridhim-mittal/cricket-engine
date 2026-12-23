#include "loader.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: loader <match file>\n";
        return 1;
    }

    vector<Ball> balls = readMatch(argv[1]);
    cout << balls.size() << " deliveries\n";

    int runs = 0, faced = 0;
    for (const auto& b : balls) {
        if (b.batter == "BB McCullum") {
            runs += b.batterRuns;
            if (!b.isWide) faced++;
        }
    }
    cout << "BB McCullum: " << runs << " off " << faced << "\n";
}