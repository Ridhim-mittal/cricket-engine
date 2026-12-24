#include "loader.h"
#include "json.hpp"

using json = nlohmann::json;

vector<Ball> readMatch(const string& path) {
    ifstream file(path);
    if (!file) {
        throw runtime_error("Could not open " + path);
    }

    const json match = json::parse(file);
    const json& info = match["info"];
    const json& people = info["registry"]["people"];

    string matchId = filesystem::path(path).stem().string();
    string team1 = info["teams"][0].get<string>();
    string team2 = info["teams"][1].get<string>();

    vector<Ball> balls;
    int inningsNumber = 0;

    string dateText = info["dates"][0].get<string>();
    dateText.erase(remove(dateText.begin(), dateText.end(), '-'), dateText.end());
    int date = stoi(dateText);
    string venue = info.value("venue", "");

    for (const auto& innings : match["innings"]) {
        inningsNumber++;
        string batting = innings["team"].get<string>();
        string bowling = (batting == team1) ? team2 : team1;
        bool superOver = innings.value("super_over", false);

        if (!innings.contains("overs")) continue;

        for (const auto& over : innings["overs"]) {
            int ballNumber = 0;

            for (const auto& ball : over["deliveries"]) {
                ballNumber++;

                Ball b;
                b.matchId = matchId;
                b.date = date;
                b.venue = venue;
                b.inningsNumber = inningsNumber;
                b.over = over["over"].get<int>();
                b.ballInOver = ballNumber;
                b.isSuperOver = superOver;

                b.battingTeam = batting;
                b.bowlingTeam = bowling;
                b.batter = ball["batter"].get<string>();
                b.bowler = ball["bowler"].get<string>();
                b.batterId = people.value(b.batter, "");
                b.bowlerId = people.value(b.bowler, "");

                b.batterRuns = ball["runs"]["batter"].get<int>();
                b.totalRuns = ball["runs"]["total"].get<int>();
                b.bowlerRuns = b.totalRuns;

                if (ball.contains("extras")) {
                    const json& extras = ball["extras"];
                    b.isWide = extras.contains("wides");
                    b.isNoBall = extras.contains("noballs");
                    b.bowlerRuns -= extras.value("byes", 0);
                    b.bowlerRuns -= extras.value("legbyes", 0);
                    b.bowlerRuns -= extras.value("penalty", 0);
                }

                if (ball.contains("wickets")) {
                    const json& wicket = ball["wickets"][0];
                    b.wicketKind = wicket["kind"].get<string>();
                    b.playerOut = wicket["player_out"].get<string>();
                    b.playerOutId = people.value(b.playerOut, "");
                }

                balls.push_back(b);
            }
        }
    }

    return balls;
}


vector<Ball>  readFolder(const string& folder)
{
    int matches = 0;
    vector<Ball> fulldata;
    for (const auto& entry : filesystem::directory_iterator(folder)) 
    {
        
        if (entry.path().extension() != ".json") continue;

        matches++;
        string path = entry.path().string();
        vector<Ball> matchdata = readMatch(path);
        fulldata.insert(fulldata.end(), matchdata.begin(), matchdata.end());


    }

    cout << matches << endl;
    return fulldata;
}