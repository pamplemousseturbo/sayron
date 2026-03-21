cmake_minimum_required(VERSION 3.21)

project(sayron VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_PREFIX_PATH "C:/Qt/6.10.2/msvc2022_64")

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(sayron
    src/main.cpp
    src/ui/MainWindow.cpp
    src/ui/MainWindow.h
    src/ui/ClientWidget.cpp
    src/ui/ClientWidget.h
    src/backend/ClientManager.cpp
    src/backend/ClientManager.h
    src/models/ClientInfo.h
)

target_include_directories(sayron PRIVATE src)
target_compile_features(sayron PRIVATE cxx_std_17)

target_link_libraries(sayron PRIVATE Qt6::Widgets)

if(WIN32)
    find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${CMAKE_PREFIX_PATH}/bin" REQUIRED)

    set_target_properties(sayron PROPERTIES WIN32_EXECUTABLE TRUE)

    add_custom_command(TARGET sayron POST_BUILD
        COMMAND "${WINDEPLOYQT_EXECUTABLE}"
            --no-translations
            --compiler-runtime
            "$<TARGET_FILE:sayron>"
        COMMENT "Deploying Qt runtime dependencies"
        VERBATIM
    )
endif()
