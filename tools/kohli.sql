SELECT
    SUM(batter_runs) AS runs,
    SUM(is_wide = 0) AS balls,
    100.0 * SUM(batter_runs) / SUM(is_wide = 0) AS strike_rate
FROM balls
WHERE batter = 'V Kohli'
  AND over BETWEEN 15 AND 19
  AND super_over = 0;