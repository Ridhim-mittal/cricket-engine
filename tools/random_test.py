"""Asks the engine and SQLite the same random questions and compares them."""
import os
import random
import sqlite3
import subprocess
import sys
import tempfile

if len(sys.argv) < 5:
    print("Usage: python random_test.py <answer_questions program> <table file> "
          "<players.csv> <database file> [how many] [seed]")
    sys.exit(1)

program, table_file, players_csv, db_path = sys.argv[1:5]
how_many = int(sys.argv[5]) if len(sys.argv) > 5 else 500
seed = int(sys.argv[6]) if len(sys.argv) > 6 else 1
random.seed(seed)

db = sqlite3.connect(db_path)
total_balls = db.execute("SELECT MAX(rowid) FROM balls").fetchone()[0]
dates = [r[0] for r in db.execute("SELECT DISTINCT date FROM balls ORDER BY date")]


def maybe(value, chance):
    return value if value and random.random() < chance else "-"


def random_question():
    # Start from a real ball, so that most questions have a real answer
    ball = db.execute("""
        SELECT batter_id, bowler_id, batting_team, bowling_team,
               (SELECT batting_hand FROM players WHERE id = batter_id),
               (SELECT bowling_style FROM players WHERE id = bowler_id)
        FROM balls WHERE rowid = ?""", (random.randint(1, total_balls),)).fetchone()

    over_lo = over_hi = date_lo = date_hi = "-"
    if random.random() < 0.6:
        over_lo, over_hi = sorted(random.randint(0, 19) for _ in range(2))
    if random.random() < 0.4:
        date_lo, date_hi = sorted(random.choice(dates).replace("-", "")
                                  for _ in range(2))
    return [
        random.choice(["none", "batter", "bowler", "team"]),
        maybe(ball[0], 0.4), maybe(ball[1], 0.3),
        maybe(ball[2], 0.25), maybe(ball[3], 0.25),
        over_lo, over_hi, date_lo, date_hi,
        maybe(ball[4], 0.25), maybe(ball[5], 0.25),
    ]


def ask_sqlite(q):
    group, batter, bowler, bat_team, bowl_team = q[:5]
    over_lo, over_hi, date_lo, date_hi, hand, style = q[5:]

    where, values = ["super_over = 0"], []
    for column, value in [("batter_id", batter), ("bowler_id", bowler),
                          ("batting_team", bat_team), ("bowling_team", bowl_team)]:
        if value != "-":
            where.append(column + " = ?")
            values.append(value)
    if over_lo != "-":
        where.append("over BETWEEN ? AND ?")
        values += [over_lo, over_hi]
    if date_lo != "-":
        where.append("REPLACE(date, '-', '') BETWEEN ? AND ?")
        values += [date_lo, date_hi]
    if hand != "-":
        where.append("""COALESCE((SELECT batting_hand FROM players
                                   WHERE id = batter_id), 'unknown') = ?""")
        values.append(hand)
    if style != "-":
        where.append("""COALESCE((SELECT bowling_style FROM players
                                   WHERE id = bowler_id), 'unknown') = ?""")
        values.append(style)

    key = {"none": "'all'", "batter": "batter_id",
           "bowler": "bowler_id", "team": "batting_team"}[group]
    rows = db.execute(f"""
        SELECT {key}, COUNT(*), SUM(batter_runs), SUM(bowler_runs),
               SUM(is_wide = 0), SUM(is_wide = 0 AND is_noball = 0),
               SUM(wicket_kind IN ('bowled', 'caught', 'caught and bowled',
                                   'lbw', 'stumped', 'hit wicket'))
        FROM balls WHERE {" AND ".join(where)}
        GROUP BY 1 ORDER BY 3 DESC""", values).fetchall()

    top = "".join(f" {r[2]}" for r in rows[:5])
    groups = "".join("|" + r[0] + "=" + ",".join(str(x) for x in r[1:])
                     for r in sorted(rows, key=lambda r: r[0].encode()))
    return "top" + top + groups


questions = [random_question() for _ in range(how_many)]

handle, path = tempfile.mkstemp(suffix=".txt")
with os.fdopen(handle, "w", encoding="utf-8", newline="\n") as f:
    for q in questions:
        f.write("\t".join(str(x) for x in q) + "\n")

result = subprocess.run([program, table_file, players_csv, path],
                        capture_output=True, text=True, encoding="utf-8")
os.remove(path)
if result.returncode != 0:
    print("The engine stopped with an error:")
    print(result.stdout[-500:], result.stderr[-500:])
    sys.exit(1)

engine_answers = result.stdout.splitlines()
if len(engine_answers) != how_many:
    print(f"Expected {how_many} answers but got {len(engine_answers)}")
    sys.exit(1)

passed = empty = 0
failures = []
for q, engine in zip(questions, engine_answers):
    sqlite = ask_sqlite(q)
    if sqlite == "top":
        empty += 1
    if engine == sqlite:
        passed += 1
    else:
        failures.append((q, engine, sqlite))

names = ["group", "batter", "bowler", "batting team", "bowling team", "over from",
         "over to", "date from", "date to", "batting hand", "bowling style"]
for q, engine, sqlite in failures[:3]:
    print("\nDIFFERENT:", ", ".join(f"{n}={v}" for n, v in zip(names, q) if v != "-"))
    print("  engine:", engine[:200])
    print("  sqlite:", sqlite[:200])

print(f"\n{passed} of {how_many} questions match (seed {seed})")
print(f"{empty} of them had no matching balls")
sys.exit(0 if passed == how_many else 1)