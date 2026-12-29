SELECT batter, SUM(batter_runs) as runs 
FROM balls
WHERE over BETWEEN 15 AND 19 AND super_over = 0
GROUP BY batter
HAVING runs >=100
ORDER BY runs 
LIMIT 10;