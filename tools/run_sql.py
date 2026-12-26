import sqlite3
import sys

if len(sys.argv) < 3:
    print("Usage: python run_sql.py <database file> <sql file>")
    sys.exit(1)

db = sqlite3.connect(sys.argv[1])
with open(sys.argv[2], encoding="utf-8") as f:
    sql = f.read()

result = db.execute(sql)
print([column[0] for column in result.description])
for row in result:
    print(row)
db.close()