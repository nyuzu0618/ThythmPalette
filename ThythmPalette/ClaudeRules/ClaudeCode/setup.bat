@echo off
rem ClaudeRules setup: move dot_claude\commands to .claude\commands
cd /d "%~dp0"

if not exist "dot_claude\commands" (
  echo dot_claude\commands not found. Setup is already done.
  pause
  exit /b 0
)

if not exist ".claude\commands" mkdir ".claude\commands"
xcopy /E /I /Y "dot_claude\commands" ".claude\commands" >nul
if errorlevel 1 (
  echo Copy failed.
  pause
  exit /b 1
)

rmdir /S /Q "dot_claude"
echo Setup complete. .claude\commands is ready. You can delete setup.bat.
pause
