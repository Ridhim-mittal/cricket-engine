#include "table.h"
#include "filter.h"
#include "aggregate.h"
#include "sort.h"
#include "join.h"
#include "check_players.h"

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
checkPlayers(table, info, playerRows);


unordered_set<string> inCsv;


    

}