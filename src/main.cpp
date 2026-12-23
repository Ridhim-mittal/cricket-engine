#include<bits/stdc++.h>
#include"json.hpp"

using namespace std;
using json = nlohmann::json;

int main(int argc, char*argv[])
{
    if(argc < 2)
    {
        cout << "Fail" << endl;
        return 1;
    }

    ifstream file(argv[1]);

    if(!file)
    {
        cout << "Could not find file" << endl;
        return 1;

    }

    json match = json::parse(file);

    const json& firstballdata = match["innings"][0]["overs"];

    int totalfirst = 0;
    for(const auto& balls : firstballdata)
    {
        for(const auto& ballby : balls["deliveries"])
        {
            totalfirst += ballby["runs"]["total"].get<int>();
        }
    }

    cout << totalfirst;
}

