@echo off
setlocal EnableDelayedExpansion

set "PROJ_DIR=%~dp0"
set "VS_PATH=C:\Program Files\Microsoft Visual Studio\18\Community"
set "VCVARS=%VS_PATH%\VC\Auxiliary\Build\vcvars64.bat"
set "JSON_HPP=%PROJ_DIR%include\nlohmann\json.hpp"
set "BUILD_DIR=%PROJ_DIR%build"
set "SRC_DIR=%PROJ_DIR%src"

echo ========================================
echo  DataMonitor - Build ^& Run
echo ========================================

:: ── 1. MSVC 환경 확인 ──────────────────────
if not exist "%VCVARS%" (
    echo [ERR] Visual Studio C++ 를 찾을 수 없습니다.
    pause & exit /b 1
)
echo [1/4] MSVC 환경 초기화 중...
call "%VCVARS%" > nul 2>&1

:: ── 2. nlohmann/json 헤더 자동 다운로드 ───
if not exist "%JSON_HPP%" (
    echo [2/4] nlohmann/json 헤더 다운로드 중...
    mkdir "%PROJ_DIR%include\nlohmann" 2>nul
    powershell -NoProfile -Command ^
        "Invoke-WebRequest -Uri 'https://github.com/nlohmann/json/releases/download/v3.11.3/json.hpp' -OutFile '%JSON_HPP%' -UseBasicParsing"
    if not exist "%JSON_HPP%" (
        echo [ERR] 다운로드 실패. 인터넷 연결을 확인하세요.
        pause & exit /b 1
    )
    echo       완료.
) else (
    echo [2/4] nlohmann/json 헤더 이미 존재. 건너뜀.
)

:: ── 3. 컴파일 ──────────────────────────────
if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"
echo [3/4] 컴파일 중...
cl.exe /std:c++17 /EHsc /utf-8 /O2 /W3 ^
    /I"%SRC_DIR%" ^
    /I"%PROJ_DIR%include" ^
    "%SRC_DIR%\main.cpp" ^
    "%SRC_DIR%\loader\JsonLoader.cpp" ^
    "%SRC_DIR%\monitor\DataMonitor.cpp" ^
    /Fe:"%BUILD_DIR%\DataMonitor.exe" ^
    /Fo:"%BUILD_DIR%\\"
if %ERRORLEVEL% neq 0 (
    echo [ERR] 컴파일 실패.
    pause & exit /b 1
)

:: ── 4. 데이터 폴더 복사 ────────────────────
if not exist "%BUILD_DIR%\data" (
    xcopy /E /I /Q "%PROJ_DIR%data" "%BUILD_DIR%\data" > nul
)

echo [4/4] 빌드 완료.
echo.
echo ========================================
echo  실행 시작
echo ========================================
echo.

cd /d "%BUILD_DIR%"
DataMonitor.exe

echo.
pause
