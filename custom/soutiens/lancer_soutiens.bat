@echo off
chcp 65001 >nul
set "SPP=C:\SPP_Classics V2\SPP_Classics_V2\SPP_Server\Server\Database"
echo.
echo  Specs soutien : Seigneur de guerre, Pisteur, Maitre des ruses, Oracle, Animiste, Eclaireur
echo  (la base doit etre lancee : option 2 du menu SPP)
echo.
"%SPP%\bin\mysql.exe" --defaults-extra-file="%SPP%\connection.cnf" --default-character-set=utf8mb4 --database=classicmangos < "%~dp0soutiens.sql"
if errorlevel 1 goto erreur
"%SPP%\bin\mysql.exe" --defaults-extra-file="%SPP%\connection.cnf" --default-character-set=utf8mb4 --database=classiccharacters < "%~dp0reset_soutiens.sql"
if errorlevel 1 goto erreur
echo. & echo  Termine. Vide le dossier C:\wow\WDB puis relance le serveur.
goto fin
:erreur
echo. & echo  ERREUR : envoie une capture a Claude.
:fin
echo.
pause
