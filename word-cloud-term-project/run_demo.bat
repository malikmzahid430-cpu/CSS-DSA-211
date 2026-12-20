@echo off
cd /d "%~dp0bin\Debug"

echo ============================================
echo  Running WordCloud.exe on testing.txt
echo ============================================
WordCloud.exe "%~dp0testing.txt" --stats --backend map --csv words.csv

echo.
echo ============================================
echo  Running Benchmark.exe (map vs unordered_map)
echo ============================================
Benchmark.exe

echo.
echo Done. cloud.html and words.csv are in bin\Debug.
pause
