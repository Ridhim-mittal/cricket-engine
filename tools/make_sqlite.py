import json
import os
import sqlite3
import sys

if len(sys.argv) < 3:
    print("Usage: python make_sqlite.py <data folder> <database file>")
    sys.exit(1)

folder, db_path = sys.argv[1], sys.argv[2]

db = sqlite3.connect(db_path)
db.execute("DROP TABLE IF EXISTS balls")
db.execute("""
    CREATE TABLE balls (
        match_id TEXT, date TEXT, venue TEXT,
        innings INT, over INT, ball INT, super_over INT,
        batting_team TEXT, batter TEXT, bowler TEXT,
        batter_runs INT, bowler_runs INT, total_runs INT,
        is_wide INT, is_noball INT,
        wicket_kind TEXT, player_out TEXT
    )
""")

for filename in os.listdir(folder):
    if not filename.endswith(".json"):
        continue
    with open(os.path.join(folder, filename), encoding="utf-8") as f:
        match = json.load(f)

    info = match["info"]
    rows = []
    for innings_no, innings in enumerate(match["innings"], start=1):
        for over in innings.get("overs", []):
            for ball_no, d in enumerate(over["deliveries"], start=1):
                extras = d.get("extras", {})
                wicket = d.get("wickets", [{}])[0]
                total = d["runs"]["total"]
                not_bowlers = (extras.get("byes", 0) + extras.get("legbyes", 0)
                               + extras.get("penalty", 0))
                rows.append((
                    filename[:-5], info["dates"][0], info.get("venue", ""),
                    innings_no, over["over"], ball_no,
                    int(innings.get("super_over", False)),
                    innings["team"], d["batter"], d["bowler"],
                    d["runs"]["batter"], total - not_bowlers, total,
                    int("wides" in extras), int("noballs" in extras),
                    wicket.get("kind", ""), wicket.get("player_out", ""),
                ))
    db.executemany("INSERT INTO balls VALUES (" + ",".join("?" * 17) + ")", rows)

db.commit()
print(db.execute("SELECT COUNT(*) FROM balls").fetchone()[0], "balls")
db.close()