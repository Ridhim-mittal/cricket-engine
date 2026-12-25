#include "loader.h"
#include "table.h"
#include "dictionary.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: loader <data folder>\n";
        return 1;
    }

    vector<Ball> balls = readFolder(argv[1]);

    Table table;
    for (const auto& b : balls) table.addBall(b);

    table.save("C:/cricket-data/ipl.bin");
    Table copy;
    copy.load("C:/cricket-data/ipl.bin");
    cout << "saved: " << table.size() << ", loaded: " << copy.size() << "\n";

 




   
}