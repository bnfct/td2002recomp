@echo off
rem tdgame: the project CLI (tdgame.py). Python 3.9 or newer.
where py >nul 2>nul
if %errorlevel%==0 (
    py -3 "%~dp0tdgame.py" %*
) else (
    python "%~dp0tdgame.py" %*
)
exit /b %errorlevel%
