import csv
import sys

import pyreadr

if len(sys.argv) < 5:
    print("Usage: python make_players.py <player_meta.rda> <bowler_styles.csv> "
          "<player_fixes.csv> <output.csv>")
    sys.exit(1)


def clean(text):
    """'Slow left-arm orthodox' and 'Slow Left arm Orthodox' become the same."""
    if not isinstance(text, str):
        return ""
    return text.replace("-", " ").strip().lower()


def batting_hand(text):
    text = clean(text)
    if text.startswith("left hand"):
        return "left"
    if text.startswith("right hand"):
        return "right"
    return ""


players = {}

meta = pyreadr.read_r(sys.argv[1])["player_meta"]
for _, row in meta.iterrows():
    player = players.setdefault(row["cricsheet_id"], ["", "", ""])
    player[0] = player[0] or row["unique_name"]
    player[1] = player[1] or batting_hand(row["batting_style"])
    player[2] = player[2] or clean(row["bowling_style"])

with open(sys.argv[2], encoding="utf-8", newline="") as f:
    for row in csv.DictReader(f):
        player = players.setdefault(row["cricsheet_id"], ["", "", ""])
        player[0] = player[0] or row["name"]
        player[2] = player[2] or clean(row["source_style"])

# Fixes come last and win over the other two sources
with open(sys.argv[3], encoding="utf-8", newline="") as f:
    for row in csv.DictReader(f):
        player = players.setdefault(row["cricsheet_id"], ["", "", ""])
        player[0] = player[0] or row["name"]
        player[1] = row["batting_hand"] or player[1]
        player[2] = clean(row["bowling_style"]) or player[2]

with open(sys.argv[4], "w", encoding="utf-8", newline="") as f:
    writer = csv.writer(f)
    writer.writerow(["cricsheet_id", "name", "batting_hand", "bowling_style"])
    for player_id, (name, hand, style) in sorted(players.items()):
        writer.writerow([player_id, name, hand or "unknown", style or "unknown"])

print(len(players), "players")