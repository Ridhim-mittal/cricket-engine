#pragma once

#include <bits/stdc++.h>

using namespace std;


inline vector<uint32_t> topN(const vector<double>& score, vector<uint32_t> players, size_t n, bool highestFirst) 
{

    sort(players.begin(), players.end(), [&](auto a, auto b) {
    if (score[a] == score[b]) return a < b;
    if (highestFirst) return score[a] > score[b];
    return score[a] < score[b];
    });

     if (players.size() > n) {
        players.resize(n);
    }

    return players;
    
}