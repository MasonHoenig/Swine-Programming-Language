@echo off
setlocal
cd /d "%~dp0"

:: Get input file from command line
if "%~1"=="" (
  echo Usage: build.bat ^<input-file^>
  exit /b 1
)

set "INPUT=%~f1"
if not exist "%INPUT%" (
  echo Input file not found: %~1
  exit /b 1
)

:: Get file path
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto novs
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -prerelease -property installationPath`) do set "VS=%%i"
if not defined VS goto novs
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul
goto build

:novs
echo Visual Studio (with the C++ workload) was not found.
echo Install Visual Studio Build Tools, then run this again.
exit /b 1

:build
where clang++ >nul 2>&1
if errorlevel 1 (
  echo clang++ not found. Install it with:  winget install LLVM.LLVM
  echo Then open a NEW terminal and run this again.
  exit /b 1
)

:: Compile with the files we want for the build
clang++ -std=c++17 -Wall ^
  -I Driver -I Lexer -I Parser -I SemanticAnalysis -I CodeGeneration ^
  main.cpp Driver\Driver.cpp Lexer\Lexer.cpp Parser\Parser.cpp SemanticAnalysis\SemanticAnalysis.cpp CodeGeneration\CodeGeneration.cpp ^
  -o compiler.exe
if errorlevel 1 (
  echo Build failed
  exit /b 1
)

echo Build succeeded: compiler.exe
compiler.exe "%INPUT%"
exit /b %errorlevel%