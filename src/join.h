#pragma once

#include "table.h"

struct PlayerRow {
    string id, hand, style;
};

struct PlayerInfo {
    Dictionary hands, styles;
    vector<uint16_t> handOf, styleOf;
};

inline vector<string> splitCsvLine(const string& line) {
    vector<string> parts(1);
    bool inQuotes = false;
    for (char c : line) {
        if (c == '"') inQuotes = !inQuotes;
        else if (c == ',' && !inQuotes) parts.push_back("");
        else if (c != '\r') parts.back() += c;
    }
    return parts;
}

inline vector<PlayerRow> readPlayers(const string& path) {
    ifstream file(path);
    if (!file) throw runtime_error("Could not open " + path);

    vector<PlayerRow> rows;
    string line;
    getline(file, line);
    while (getline(file, line)) {
        vector<string> parts = splitCsvLine(line);
        if (parts.size() < 4) continue;
        rows.push_back({parts[0], parts[2], parts[3]});
    }
    return rows;
}

inline PlayerInfo joinPlayers(const Table& table, const vector<PlayerRow>& rows) {
    PlayerInfo info;
    info.hands.encode("unknown");
    info.styles.encode("unknown");
    info.handOf.assign(table.playerNames.size(), 0);
    info.styleOf.assign(table.playerNames.size(), 0);

    // build
    unordered_map<string, PlayerRow> byId;
    for (const auto& row : rows) {
        byId[row.id] = row;
    }

    // probe
    for (size_t p = 0; p < table.playerNames.size(); p++) {
        auto it = byId.find(table.players.decode(p));
        if (it == byId.end()) continue;

        info.handOf[p] = info.hands.encode(it->second.hand);
        info.styleOf[p] = info.styles.encode(it->second.style);
    }

    return info;
}