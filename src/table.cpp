#include "table.h"

Table::Table() {
    addPlayer("", "");
    wicketKinds.encode("");
}

uint16_t Table::addPlayer(const string& id, const string& name) {
    uint16_t code = players.encode(id);
    if (code == playerNames.size()) {
        playerNames.push_back(name);
    }
    return code;
}

void Table::addBall(const Ball& b) {
    uint16_t m = matches.encode(b.matchId);
    if (m == matchDate.size()) {
        matchDate.push_back(b.date);
        matchVenue.push_back(venues.encode(b.venue));
    }
    matchId.push_back(m);
    inningsNumber.push_back(b.inningsNumber);
    over.push_back(b.over);
    ballInOver.push_back(b.ballInOver);
    isSuperOver.push_back(b.isSuperOver);

    battingTeam.push_back(teams.encode(b.battingTeam));
    bowlingTeam.push_back(teams.encode(b.bowlingTeam));
    batter.push_back(addPlayer(b.batterId, b.batter));
    bowler.push_back(addPlayer(b.bowlerId, b.bowler));

    batterRuns.push_back(b.batterRuns);
    bowlerRuns.push_back(b.bowlerRuns);
    totalRuns.push_back(b.totalRuns);
    isWide.push_back(b.isWide);
    isNoBall.push_back(b.isNoBall);

    wicketKind.push_back(wicketKinds.encode(b.wicketKind));
    playerOut.push_back(addPlayer(b.playerOutId, b.playerOut));
}

size_t Table::size() const {
    return matchId.size();
}


int Table::findPlayer(const string& name) const {
    for (size_t i = 0; i < playerNames.size(); i++) {
        if (playerNames[i] == name) return i;
    }
    return -1;
}