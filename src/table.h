#pragma once

#include <bits/stdc++.h>

#include "dictionary.h"
#include "loader.h"

using namespace std;

struct Table {
    Dictionary matches, teams, players, wicketKinds;
    vector<string> playerNames;

    Dictionary venues;
    vector<uint32_t> matchDate;
    vector<uint16_t> matchVenue;

    vector<uint16_t> matchId, over;
    vector<uint16_t> battingTeam, bowlingTeam;
    vector<uint16_t> batter, bowler, playerOut;

    vector<uint8_t> inningsNumber, ballInOver, isSuperOver;
    vector<uint8_t> batterRuns, bowlerRuns, totalRuns;
    vector<uint8_t> isWide, isNoBall, wicketKind;

    Table();
    uint16_t addPlayer(const string& id, const string& name);
    int findPlayer(const string& name) const;
    void addBall(const Ball& b);
    size_t size() const;
    void save(const string& path) const;
    void load(const string& path);
};