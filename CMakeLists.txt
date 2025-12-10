cmake_minimum_required(VERSION 3.5)

project(ReactionTrainer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Настройки Qt
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

find_package(Qt5 COMPONENTS Widgets REQUIRED)

# Основное приложение
add_executable(ReactionTrainer
    src/main.cpp
    src/reactiontrainer.cpp
    src/reactiontrainer.h
    src/reactiontrainer.ui
)

target_link_libraries(ReactionTrainer PRIVATE Qt5::Widgets)

# Тесты (отдельно)
find_package(Qt5Test QUIET)
if(Qt5Test_FOUND AND EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/tests/reaction_tests.cpp)
    enable_testing()

    add_executable(ReactionTrainerTest
        tests/reaction_tests.cpp
        src/reactiontrainer.cpp
        src/reactiontrainer.h
        src/reactiontrainer.ui
    )

    target_link_libraries(ReactionTrainerTest PRIVATE Qt5::Widgets Qt5::Test)

    target_include_directories(ReactionTrainerTest PRIVATE
        src
        ${Qt5Widgets_INCLUDE_DIRS}
        ${Qt5Test_INCLUDE_DIRS}
    )

    add_test(NAME ReactionTrainerTest COMMAND ReactionTrainerTest)
endif()
