#include "loader.h"
#include "table.h"

int main(int argc, char* argv[]) {
    if (argc < 3) {
        cout << "Usage: loader <data folder> <output file>\n";
        return 1;
    }

    Table table;
    int matches = 0, failed = 0;

    for (const auto& entry : filesystem::directory_iterator(argv[1])) {
        if (entry.path().extension() != ".json") continue;
        string path = entry.path().string();

        try {
            vector<Ball> balls = readMatch(path);
            for (const auto& b : balls) table.addBall(b);
            matches++;
            if (matches % 100 == 0) cout << matches << " matches so far...\n";
        } catch (const exception& e) {
            cout << "Problem in " << path << ": " << e.what() << "\n";
            failed++;
        }
    }

    table.save(argv[2]);

    cout << matches << " matches, " << failed << " failed\n";
    cout << table.size() << " balls\n";
    cout << filesystem::file_size(argv[2]) << " bytes\n";
}