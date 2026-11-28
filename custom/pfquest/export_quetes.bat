@echo off
chcp 65001 >nul
set "SPP=C:\SPP_Classics V2\SPP_Classics_V2\SPP_Server\Server\Database"
echo.
echo  Export des titres de quetes custom (lecture seule)
echo  (la base doit etre lancee : option 2 du menu SPP)
echo.
"%SPP%\bin\mysql.exe" --defaults-extra-file="%SPP%\connection.cnf" --default-character-set=utf8mb4 --database=classicmangos -N -B < "%~dp0export_quetes.sql" > "%~dp0quetes_export.tsv"
if errorlevel 1 (echo. & echo  ERREUR : envoie une capture a Claude.) else (echo. & echo  Termine. Dis-le a Claude.)
echo.
pause
