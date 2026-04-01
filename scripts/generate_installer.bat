:: Ce script à été générer à l'aide d'une intelligence artificielle
@ECHO OFF

:: ============================================================
:: Script pour générer l'exécutable et l'installeur de PathOfPain
:: Auteur : Froidevaux Ethan
:: Date : 2026
:: ============================================================

set QTFOLDER=C:\Qt
set QTVERSION=6.10.1
set MINGW_VERSION=1310
set QTIFW_VERSION=4.11
set APP_NAME=PathOfPain

set PATH=%PATH%;%QTFOLDER%\%QTVERSION%\mingw_64\bin;%QTFOLDER%\Tools\CMake_64\bin;%QTFOLDER%\Tools\mingw%MINGW_VERSION%_64\bin

set SCRIPT_DIR=%~dp0
set BUILD_DIR=%SCRIPT_DIR%..\src\build
set INSTALL_DIR=%SCRIPT_DIR%..\release
set SOURCE_DIR=%SCRIPT_DIR%..\src
set RES_DIR=%SCRIPT_DIR%..\res
set INSTALLER_DIR=%SCRIPT_DIR%installer
set INSTALLER_DATA_DIR=%SCRIPT_DIR%installer\packages\com.pathofpain.game\data
set INSTALLER_OUT=%SCRIPT_DIR%..\PathOfPain-Installer.exe

:: ============================================================
:: NETTOYAGE
:: ============================================================
echo [0/5] Nettoyage...
if exist "%BUILD_DIR%\CMakeCache.txt" del /Q "%BUILD_DIR%\CMakeCache.txt"
if exist "%BUILD_DIR%\CMakeFiles" rmdir /S /Q "%BUILD_DIR%\CMakeFiles"
if exist "%INSTALL_DIR%" rmdir /S /Q "%INSTALL_DIR%"
mkdir "%INSTALL_DIR%"

:: ============================================================
:: BUILD
:: ============================================================
if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"
cd "%BUILD_DIR%"

echo [1/5] Configuration CMake...
cmake "%SOURCE_DIR%" -G "MinGW Makefiles" ^
    -DCMAKE_C_COMPILER="%QTFOLDER%/Tools/mingw%MINGW_VERSION%_64/bin/gcc.exe" ^
    -DCMAKE_CXX_COMPILER="%QTFOLDER%/Tools/mingw%MINGW_VERSION%_64/bin/g++.exe" ^
    -DCMAKE_MAKE_PROGRAM="%QTFOLDER%/Tools/mingw%MINGW_VERSION%_64/bin/mingw32-make.exe" ^
    -DCMAKE_BUILD_TYPE=Release ^
    -DCMAKE_INSTALL_PREFIX="%INSTALL_DIR%" ^
    -DCMAKE_PREFIX_PATH="%QTFOLDER%\%QTVERSION%\mingw_64"
IF ERRORLEVEL 1 GOTO errorHandling

echo [2/5] Compilation...
cmake --build . -- -j2
IF ERRORLEVEL 1 GOTO errorHandling

echo [3/5] Installation...
if not exist "%INSTALL_DIR%\bin" mkdir "%INSTALL_DIR%\bin"
cmake --install .
IF ERRORLEVEL 1 GOTO errorHandling

:: Déplacer le .exe à la racine de release/
move "%INSTALL_DIR%\bin\%APP_NAME%.exe" "%INSTALL_DIR%\%APP_NAME%.exe"
rmdir /S /Q "%INSTALL_DIR%\bin"

:: Déploiement des DLL Qt à côté du .exe
%QTFOLDER%\%QTVERSION%\mingw_64\bin\windeployqt.exe "%INSTALL_DIR%\%APP_NAME%.exe" --dir "%INSTALL_DIR%"
IF ERRORLEVEL 1 GOTO errorDeploy

:: Suppression des dossiers inutiles créés par windeployqt
if exist "%INSTALL_DIR%\translations" rmdir /S /Q "%INSTALL_DIR%\translations"
if exist "%INSTALL_DIR%\tls" rmdir /S /Q "%INSTALL_DIR%\tls"

:: Copie de res/ directement à côté du .exe
xcopy "%RES_DIR%" "%INSTALL_DIR%\res\" /E /Y /I

:: Copie de l'icône à la racine pour l'installeur
copy "%RES_DIR%\icon.ico" "%INSTALL_DIR%\icon.ico"

:: Copie de levels/ directement à côté du .exe
xcopy "%SOURCE_DIR%\levels" "%INSTALL_DIR%\levels\" /E /Y /I

echo Compilation et déploiement réussis !

:: ============================================================
:: GENERATION DE L'INSTALLEUR
:: ============================================================
echo [4/5] Préparation des fichiers pour l'installeur...

if exist "%INSTALLER_DATA_DIR%" rmdir /S /Q "%INSTALLER_DATA_DIR%"
mkdir "%INSTALLER_DATA_DIR%"

:: Copie de tout le release dans data/ (structure identique)
xcopy "%INSTALL_DIR%\*" "%INSTALLER_DATA_DIR%\" /E /Y /I
IF ERRORLEVEL 1 GOTO errorInstaller

echo [5/5] Génération de l'installeur...
%QTFOLDER%\Tools\QtInstallerFramework\%QTIFW_VERSION%\bin\binarycreator.exe ^
    --config "%INSTALLER_DIR%\config\config.xml" ^
    --packages "%INSTALLER_DIR%\packages" ^
    "%INSTALLER_OUT%"
IF ERRORLEVEL 1 GOTO errorInstaller

echo.
echo ============================================================
echo  Succes !
echo  - Release    : %INSTALL_DIR%\%APP_NAME%.exe
echo  - Installeur : %INSTALLER_OUT%
echo ============================================================
pause
exit 0

:errorHandling
echo Erreur de compilation ou d'installation !
echo Verifiez les versions Qt (%QTVERSION%) et MinGW (%MINGW_VERSION%).
pause
exit 1

:errorDeploy
echo Erreur de deploiement avec windeployqt !
pause
exit 1

:errorInstaller
echo Erreur lors de la generation de l'installeur !
echo Verifiez que QtIFW est installe dans :
echo %QTFOLDER%\Tools\QtInstallerFramework\%QTIFW_VERSION%
pause
exit 1
