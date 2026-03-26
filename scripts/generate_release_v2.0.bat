@ECHO OFF

:: Script pour générer l'exécutable et l'installeur de PathOfPain
:: Auteur : Froidevaux Ethan
:: Date   : 2026

:: ============================================================
:: CONFIGURATION - Modifier selon votre installation
:: ============================================================
set QTFOLDER=C:\Qt
set QTVERSION=6.10.1
set MINGW_VERSION=1310
set QTIFW_VERSION=4.11

set APP_NAME=PathOfPain

set PATH=%PATH%;%QTFOLDER%\%QTVERSION%\mingw_64\bin;%QTFOLDER%\Tools\CMake_64\bin

:: ============================================================
:: VARIABLES LOCALES
:: ============================================================
set SCRIPT_DIR=%~dp0
set BUILD_DIR=%SCRIPT_DIR%..\src\build
set INSTALL_DIR=%SCRIPT_DIR%..\release
set SOURCE_DIR=%SCRIPT_DIR%..\src
set INSTALLER_DIR=%SCRIPT_DIR%installer
set INSTALLER_DATA_DIR=%SCRIPT_DIR%installer\packages\com.pathofpain.game\data
set INSTALLER_OUT=%SCRIPT_DIR%..\PathOfPain-Installer.exe

:: ============================================================
:: BUILD
:: ============================================================

if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"
cd "%BUILD_DIR%"

echo [1/5] Configuration CMake...
:: Nettoyage du cache CMake si existant
if exist "%BUILD_DIR%\CMakeCache.txt" del /Q "%BUILD_DIR%\CMakeCache.txt"
if exist "%BUILD_DIR%\CMakeFiles" rmdir /S /Q "%BUILD_DIR%\CMakeFiles"

cmake "%SOURCE_DIR%" -G "MinGW Makefiles" ^
    -DCMAKE_C_COMPILER="%QTFOLDER%/Tools/mingw%MINGW_VERSION%_64/bin/gcc.exe" ^
    -DCMAKE_CXX_COMPILER="%QTFOLDER%/Tools/mingw%MINGW_VERSION%_64/bin/g++.exe" ^
    -DCMAKE_MAKE_PROGRAM="%QTFOLDER%/Tools/mingw%MINGW_VERSION%_64/bin/mingw32-make.exe" ^
    -DCMAKE_BUILD_TYPE=%BUILD_TYPE% ^
    -DCMAKE_INSTALL_PREFIX="%INSTALL_DIR%" ^
    -DCMAKE_PREFIX_PATH="%QTFOLDER%\%QTVERSION%\mingw_64"
IF ERRORLEVEL 1 GOTO errorHandling

echo [2/5] Compilation...
cmake --build . -- -j2
IF ERRORLEVEL 1 GOTO errorHandling

echo [3/5] Installation...
cmake --install .
IF ERRORLEVEL 1 GOTO errorHandling

cmake --build . --target clean -- -j2

cd ..\..\scripts

:: Déplacement de l'exe
move ..\src\release\bin\*.exe %INSTALL_DIR%\.
rmdir /S /Q ..\src\release\bin

:: Copie des ressources
if not exist "%INSTALL_DIR%\res" mkdir "%INSTALL_DIR%\res"
xcopy "%SOURCE_DIR%\res" "%INSTALL_DIR%\res\" /E /Y

:: Déploiement windeployqt
%QTFOLDER%\%QTVERSION%\mingw_64\bin\windeployqt.exe "%INSTALL_DIR%\bin\%APP_NAME%.exe" --dir "%INSTALL_DIR%"
IF ERRORLEVEL 1 GOTO errorDeploy

:: Suppression des dossiers inutiles
if exist "%INSTALL_DIR%\translations" rmdir /S /Q "%INSTALL_DIR%\translations"
if exist "%INSTALL_DIR%\tls" rmdir /S /Q "%INSTALL_DIR%\tls"

echo Compilation et deploiement reussis !

:: ============================================================
:: GENERATION DE L'INSTALLEUR
:: ============================================================

echo [4/5] Preparation des fichiers pour l'installeur...

:: Nettoyage et recréation du dossier data
if exist "%INSTALLER_DATA_DIR%" rmdir /S /Q "%INSTALLER_DATA_DIR%"
mkdir "%INSTALLER_DATA_DIR%"

:: Copie de tout le contenu du release dans data/
xcopy "%INSTALL_DIR%\*" "%INSTALLER_DATA_DIR%\" /E /Y /I
IF ERRORLEVEL 1 GOTO errorInstaller

:: Copie des assets du jeu (levels, images, sounds)
if exist "..\levels" xcopy "..\levels" "%INSTALLER_DATA_DIR%\levels\" /E /Y /I
if exist "..\images" xcopy "..\images" "%INSTALLER_DATA_DIR%\images\" /E /Y /I
if exist "..\sounds" xcopy "..\sounds" "%INSTALLER_DATA_DIR%\sounds\" /E /Y /I

echo [5/5] Generation de l'installeur...
%QTFOLDER%\Tools\QtInstallerFramework\%QTIFW_VERSION%\bin\binarycreator.exe ^
    --config "%INSTALLER_DIR%\config\config.xml" ^
    --packages "%INSTALLER_DIR%\packages" ^
    "%INSTALLER_OUT%"
IF ERRORLEVEL 1 GOTO errorInstaller

echo.
echo ============================================================
echo  Succes ! Fichiers generes :
echo  - Release : %INSTALL_DIR%\%APP_NAME%.exe
echo  - Installeur : %INSTALLER_OUT%
echo ============================================================
pause
exit 0

:errorHandling
echo Erreur de compilation ou d'installation !
echo Verifiez les versions Qt (%QTVERSION%) et MinGW (%MINGW_VERSION%) dans le script.
cd ..\..\scripts
pause
exit 1

:errorDeploy
echo Erreur de deploiement avec windeployqt !
pause
exit 1

:errorInstaller
echo Erreur lors de la generation de l'installeur !
echo Verifiez que QtIFW %QTIFW_VERSION% est installe dans %QTFOLDER%\QtIFW-%QTIFW_VERSION%
pause
exit 1