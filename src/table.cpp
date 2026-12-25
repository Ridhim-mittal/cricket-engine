#include "table.h"
#include "binary_io.h"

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

void Table::save(const string& path) const {
    ofstream out(path, ios::binary);
    if (!out) throw runtime_error("Could not open " + path);

    out.write("CRK1", 4);

    matches.save(out);
    teams.save(out);
    players.save(out);
    wicketKinds.save(out);
    venues.save(out);

    writeNames(out, playerNames);

    writeColumn(out, matchDate);
    writeColumn(out, matchVenue);

    writeColumn(out, matchId);
    writeColumn(out, over);
    writeColumn(out, battingTeam);
    writeColumn(out, bowlingTeam);
    writeColumn(out, batter);
    writeColumn(out, bowler);
    writeColumn(out, playerOut);
    writeColumn(out, inningsNumber);
    writeColumn(out, ballInOver);
    writeColumn(out, isSuperOver);
    writeColumn(out, batterRuns);
    writeColumn(out, bowlerRuns);
    writeColumn(out, totalRuns);
    writeColumn(out, isWide);
    writeColumn(out, isNoBall);
    writeColumn(out, wicketKind);

    out.close();
    if (!out) throw runtime_error("Could not write " + path);
}

void Table::load(const string& path) {
    ifstream in(path, ios::binary);
    if (!in) throw runtime_error("Could not open " + path);

    char marker[4];
    in.read(marker, 4);
    if (!in || string(marker, 4) != "CRK1") {
        throw runtime_error("Not a CRK1 file: " + path);
    }

    matches.load(in);
    teams.load(in);
    players.load(in);
    wicketKinds.load(in);
    venues.load(in);

    readNames(in, playerNames);

    readColumn(in, matchDate);
    readColumn(in, matchVenue);

    readColumn(in, matchId);
    readColumn(in, over);
    readColumn(in, battingTeam);
    readColumn(in, bowlingTeam);
    readColumn(in, batter);
    readColumn(in, bowler);
    readColumn(in, playerOut);
    readColumn(in, inningsNumber);
    readColumn(in, ballInOver);
    readColumn(in, isSuperOver);
    readColumn(in, batterRuns);
    readColumn(in, bowlerRuns);
    readColumn(in, totalRuns);
    readColumn(in, isWide);
    readColumn(in, isNoBall);
    readColumn(in, wicketKind);

    size_t n = matchId.size();
    if (over.size() != n ||
        battingTeam.size() != n ||
        bowlingTeam.size() != n ||
        batter.size() != n ||
        bowler.size() != n ||
        playerOut.size() != n ||
        inningsNumber.size() != n ||
        ballInOver.size() != n ||
        isSuperOver.size() != n ||
        batterRuns.size() != n ||
        bowlerRuns.size() != n ||
        totalRuns.size() != n ||
        isWide.size() != n ||
        isNoBall.size() != n ||
        wicketKind.size() != n) {
        throw runtime_error("Columns have different lengths");
    }
}