#pragma once

#include <bits/stdc++.h>

using namespace std;

struct Ball {
    string matchId;
    int inningsNumber = 0;
    int over = 0;
    int ballInOver = 0;
    bool isSuperOver = false;

    string battingTeam;
    string bowlingTeam;
    string batter;
    string batterId;
    string bowler;
    string bowlerId;

    int batterRuns = 0;
    int bowlerRuns = 0;
    int totalRuns = 0;
    bool isWide = false;
    bool isNoBall = false;
    string wicketKind;
    string playerOut;
    string playerOutId;

    int date = 0;
    string venue;
};

vector<Ball> readMatch(const string& path);
vector<Ball> readFolder(const string& folder);