cmake_minimum_required(VERSION 3.5)

project(PathOfPain VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt installation path (à définir via CMake ou CLion)
# Exemple : -DCMAKE_PREFIX_PATH="C:/Qt/6.10.1/mingw_64"
if(NOT DEFINED CMAKE_PREFIX_PATH)
	message(FATAL_ERROR "CMAKE_PREFIX_PATH must point to your Qt installation (e.g., C:/Qt/6.10.1/mingw_64)")
endif()

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
find_package(Qt6 REQUIRED COMPONENTS Multimedia SvgWidgets)

# Setup Qt project
qt_standard_project_setup()

set(PROJECT_SOURCES
        main.cpp
        mainfrm.cpp
        mainfrm.h
        mainfrm.ui
		level.cpp
		level.h
		obstacle.cpp
		obstacle.h
		FinishPoint.cpp
		FinishPoint.h
		Trigger.cpp
		Trigger.h
		levelloader.cpp
		levelloader.h
		gamemenu.cpp
		gamemenu.h
		statistiques.cpp
		statistiques.h
		boss.cpp
		boss.h
		startmenu.cpp
		startmenu.h
)



if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(PathOfPain
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
	app.rc
        gamecanvas.h
        gamecore.h
        gamescene.h
        gameview.h
		resources.h
		sprite.h
		spritetickhandler.h
		utilities.h
        gamecanvas.cpp
        gamecore.cpp
        gamescene.cpp
        gameview.cpp
		resources.cpp
		sprite.cpp
		spritetickhandler.cpp
		utilities.cpp
    )
	# Define target properties for Android with Qt 6 as:
	#    set_property(TARGET PathOfPain APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
	#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
	# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
	if(ANDROID)
		add_library(PathOfPain SHARED
				${PROJECT_SOURCES}
		)
		# Define properties for Android with Qt 5 after find_package() calls as:
		#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
	else()
		add_executable(PathOfPain
				${PROJECT_SOURCES}
		)
	endif()
endif()

# Il faut ajouter *MANUELLEMENT* cette ligne afin de pouvoir faire une promotion de Widget dans un UI.
target_include_directories(PathOfPain PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(PathOfPain PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
target_link_libraries(PathOfPain PRIVATE Qt6::Multimedia)
target_link_libraries(PathOfPain PRIVATE Qt6::SvgWidgets)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
	set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.PathOfPain)
endif()
set_target_properties(PathOfPain PROPERTIES
		${BUNDLE_ID_OPTION}
		MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
		MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
		MACOSX_BUNDLE TRUE
		WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS PathOfPain
		BUNDLE DESTINATION .
		LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
		RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
	qt_finalize_executable(PathOfPain)
endif()

