#include "loader.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: loader <match file>\n";
        return 1;
    }

    vector<Ball> fulldata = readFolder(argv[1]);


    int kohliruns=0;

    for(const auto& it : fulldata)
    {
        if(it.batterId ==  "ba607b88")
        {
            if(!it.isSuperOver)
            {
                kohliruns+=it.batterRuns;
            }
            
        }
    }

    cout << kohliruns;
}