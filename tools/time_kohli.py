import sqlite3
import sys
import time

if len(sys.argv) < 2:
    print("Usage: python time_kohli.py <database file>")
    sys.exit(1)

DEATH = """
    SELECT SUM(batter_runs), SUM(is_wide = 0)
    FROM balls
    WHERE batter = 'V Kohli'
      AND over BETWEEN 15 AND 19
      AND super_over = 0
"""

LEFT_ARM_SPIN = """
    SELECT SUM(batter_runs), SUM(is_wide = 0)
    FROM balls
    JOIN players ON players.id = balls.bowler_id
    WHERE batter = 'V Kohli'
      AND super_over = 0
      AND bowling_style IN ('slow left arm orthodox', 'left arm wrist spin')
"""

# Copy the database into memory, so the disk doesn't slow SQLite down
# and your database file isn't changed
db = sqlite3.connect(":memory:")
sqlite3.connect(sys.argv[1]).backup(db)


def time_query(name, sql):
    db.execute(sql).fetchone()          # warm up
    times = []
    for _ in range(21):
        start = time.perf_counter()
        answer = db.execute(sql).fetchone()
        times.append((time.perf_counter() - start) * 1000)
    times.sort()
    print(f"{name:<26}{times[10]:.3f} ms   ({answer[0]} off {answer[1]})")


balls = db.execute("SELECT COUNT(*) FROM balls").fetchone()[0]
print(f"SQLite without an index, {balls} balls")
time_query("Kohli in overs 16-20", DEATH)
time_query("Kohli vs left-arm spin", LEFT_ARM_SPIN)

db.execute("CREATE INDEX balls_batter ON balls (batter)")
print("SQLite with an index on batter")
time_query("Kohli in overs 16-20", DEATH)
time_query("Kohli vs left-arm spin", LEFT_ARM_SPIN)