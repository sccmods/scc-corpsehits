@echo off
rem Builds test\scan_test.exe (in out\obj\CorpseHits-tests) and runs it on a game exe, read only:
rem   test\run.bat [Conviction_game.exe]
rem Default: SCC_GAME_EXE, else the usual install. Retail 1.04 and Ubisoft Connect 2015 are both checked.
setlocal
for %%I in ("%~dp0..\..\..") do set "ROOT=%%~fI"
set "EXE=%~1"
if not defined EXE set "EXE=%SCC_GAME_EXE%"
if not defined EXE set "EXE=C:\Games\Splinter Cell Conviction\src\system\Conviction_game.exe"
call "%ROOT%\common\msvc.bat"
if errorlevel 1 exit /b 1
set "OBJ=%ROOT%\out\obj\CorpseHits-tests"
if not exist "%OBJ%" mkdir "%OBJ%"
cl /nologo /std:c++17 /O2 /W4 /EHs-c- /I"%ROOT%\common" "%~dp0scan_test.cpp" /Fo"%OBJ%\\" /Fe"%OBJ%\scan_test.exe"
if errorlevel 1 exit /b 1
"%OBJ%\scan_test.exe" "%EXE%"
set "RC=%ERRORLEVEL%"
echo exit=%RC%
exit /b %RC%
