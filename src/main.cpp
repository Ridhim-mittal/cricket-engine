#include "loader.h"
#include "table.h"
#include "dictionary.h"

int main(int argc, char* argv[]) {
    if (argc < 3) {
        cout << "Usage: loader <data folder> <output file>\n";
        return 1;
    }

    vector<Ball> balls = readFolder(argv[1]);

    Table table;
    for (const auto& b : balls) table.addBall(b);

    table.save(argv[2]);
    cout << "balls: " << table.size() << "\n";
    cout << "file size: " << filesystem::file_size(argv[2]) << " bytes\n";
}