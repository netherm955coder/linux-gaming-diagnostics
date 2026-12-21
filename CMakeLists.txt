cmake_minimum_required(VERSION 3.21)
project(linux-gaming-diagnostics LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Gui Network Qml Quick QuickControls2 DBus Test)

# Everything but main.cpp, shared by the app and the tests, so each source
# compiles once and a new file in src/ needs no line here.
file(GLOB linux-gaming-diagnostics_sources CONFIGURE_DEPENDS src/*.cpp src/*.h)
list(REMOVE_ITEM linux-gaming-diagnostics_sources ${CMAKE_SOURCE_DIR}/src/main.cpp)
add_library(linux-gaming-diagnostics_core STATIC ${linux-gaming-diagnostics_sources})
target_include_directories(linux-gaming-diagnostics_core PUBLIC src)
target_link_libraries(linux-gaming-diagnostics_core PUBLIC
  Qt6::Core Qt6::Gui Qt6::Network Qt6::Qml Qt6::Quick Qt6::QuickControls2 Qt6::DBus)
target_compile_options(linux-gaming-diagnostics_core PUBLIC -Wall -Wextra)

add_executable(linux-gaming-diagnostics src/main.cpp src/resources.qrc)
target_link_libraries(linux-gaming-diagnostics PRIVATE linux-gaming-diagnostics_core)

# The tests load the real Main.qml, so they carry the resources too.
enable_testing()
add_executable(linux-gaming-diagnostics_tests tests/linux-gaming-diagnostics_tests.cpp src/resources.qrc)
target_link_libraries(linux-gaming-diagnostics_tests PRIVATE linux-gaming-diagnostics_core Qt6::Test)
add_test(NAME linux-gaming-diagnostics_tests COMMAND linux-gaming-diagnostics_tests)
set_tests_properties(linux-gaming-diagnostics_tests PROPERTIES ENVIRONMENT QT_QPA_PLATFORM=offscreen)

# `cmake --install build --prefix ~/.local` puts the app in the launcher
# before it is packaged; a package installs the same files under /usr.
include(GNUInstallDirs)
install(TARGETS linux-gaming-diagnostics RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES share/linux-gaming-diagnostics.desktop DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
install(FILES share/linux-gaming-diagnostics.svg DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps)
install(FILES LICENSE DESTINATION ${CMAKE_INSTALL_DATADIR}/licenses/linux-gaming-diagnostics)
