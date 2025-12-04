@ECHO OFF

:: Script pour générer l'exécutable GameFramework en mode release avec CMake
:: Auteur : Jérôme Conus
:: Date   : 23.01.2024

:: Configurer les chemins et versions
set QTFOLDER=C:\Qt
set QTVERSION=6.8.0
set MINGW_VERSION=1310

:: Configurer le nom de l'exécutable
set APP_NAME=GameFramework

set PATH=%PATH%;%QTFOLDER%\%QTVERSION%\mingw_64\bin;%QTFOLDER%\Tools\CMake_64\bin

echo %PATH%

:: Variables locales
set BUILD_DIR=..\src\build
set INSTALL_DIR=..\release
set SOURCE_DIR=..
set BUILD_TYPE=Release

:: Créer le dossier de build s'il n'existe pas
if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"

:: Aller dans le dossier de build
cd "%BUILD_DIR%"

:: Configuration avec CMake
::cmake "%SOURCE_DIR%" -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=%BUILD_TYPE% -DCMAKE_INSTALL_PREFIX="%INSTALL_DIR%" -DQt6_DIR="%QTFOLDER%\lib\cmake\Qt6" -B "%BUILD_DIR%"

:: Configuration avec CMake
cmake "%SOURCE_DIR%" -G "MinGW Makefiles" ^
	-DCMAKE_C_COMPILER="%QTFOLDER%/Tools/mingw%MINGW_VERSION%_64/bin/gcc.exe" ^
	-DCMAKE_CXX_COMPILER="%QTFOLDER%/Tools/mingw%MINGW_VERSION%_64/bin/g++.exe" ^
	-DCMAKE_MAKE_PROGRAM="%QTFOLDER%/Tools/mingw%MINGW_VERSION%_64/bin/mingw32-make.exe" ^
    -DCMAKE_BUILD_TYPE=%BUILD_TYPE% ^
    -DCMAKE_INSTALL_PREFIX="%INSTALL_DIR%" ^
    -DQt6_DIR="%QTFOLDER%\%QTVERSION%\lib\cmake\Qt6"
	
IF ERRORLEVEL 1 GOTO errorHandling

echo Configuration terminée

:: Compilation
echo Compilation
cmake --build . --config %BUILD_TYPE% -- -j2
IF ERRORLEVEL 1 GOTO errorHandling

echo Compilation terminée

:: Installation
cmake --install .
IF ERRORLEVEL 1 GOTO errorHandling

echo Edition des liens terminée

:: Nettoyage des fichiers temporaires de build
cmake --build . --target clean -- -j2

echo Nettoyage terminé

:: Retour au répertoire des scripts
cd ..\..\scripts

:: Déplacement de l'exe en dehors du dossier bin
move ..\src\release\bin\*.exe %INSTALL_DIR%\.
rmdir /S /Q ..\src\release\bin

:: Copie des fichiers supplémentaires (ressources)
if not exist "%INSTALL_DIR%\res" mkdir "%INSTALL_DIR%\res"
xcopy "%SOURCE_DIR%\res" "%INSTALL_DIR%\res\" /E /Y

:: Déploiement avec windeployqt
%QTFOLDER%\%QTVERSION%\mingw_64\bin\windeployqt.exe "%INSTALL_DIR%\%APP_NAME%.exe" --dir "%INSTALL_DIR%"
IF ERRORLEVEL 1 GOTO errorDeploy

:: Suppression des dossiers inutiles créés par windeployqt
if exist "%INSTALL_DIR%\translations" rmdir /S /Q "%INSTALL_DIR%\translations"
if exist "%INSTALL_DIR%\tls" rmdir /S /Q "%INSTALL_DIR%\tls"

:: Fin du script
echo Compilation et déploiement réussis !
pause
exit 0

:errorHandling
echo Erreur de compilation ou d'installation !
echo Vérifiez dans le script que les numéros de version de Qt et de MinGW soient correctes.

:: Retour au répertoire des scripts
cd ..\..\scripts

pause
exit 1

:errorDeploy
echo Erreur de déploiement avec windeployqt !
pause
exit 1
