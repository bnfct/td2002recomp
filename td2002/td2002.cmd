@echo off
rem td2002: the project CLI (td2002.py). Python 3.9 or newer.
where py >nul 2>nul
if %errorlevel%==0 (
    py -3 "%~dp0td2002.py" %*
) else (
    python "%~dp0td2002.py" %*
)
exit /b %errorlevel%
