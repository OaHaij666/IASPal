cmake_minimum_required(VERSION 3.22)

if(CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
    project(IASPalNative LANGUAGES CXX)
    include(CTest)
endif()

option(IASPAL_UE4SS_MOD "Build the UE4SS Win64 runtime" OFF)
set(IASPAL_JSON_SOURCE "" CACHE PATH "Path to a local nlohmann/json v3.12.0 checkout")

if(NOT TARGET nlohmann_json::nlohmann_json)
    if(IASPAL_JSON_SOURCE)
        add_subdirectory("${IASPAL_JSON_SOURCE}" "${CMAKE_CURRENT_BINARY_DIR}/json" EXCLUDE_FROM_ALL)
    else()
        find_package(nlohmann_json 3.12.0 EXACT QUIET)
    endif()
    if(NOT TARGET nlohmann_json::nlohmann_json)
        include(FetchContent)
        FetchContent_Declare(iaspal_json
            GIT_REPOSITORY https://github.com/nlohmann/json.git
            GIT_TAG 55f93686c01528224f448c19128836e7df245f72)
        FetchContent_MakeAvailable(iaspal_json)
    endif()
endif()

add_library(iaspal_game STATIC
    ../solver.cpp ../curves.cpp
    pose.cpp physics.cpp point_definition.cpp
    secondary_builtins.cpp secondary_chain.cpp secondary_constraints.cpp secondary_contact.cpp
    secondary_direct.cpp secondary_extra_component.cpp secondary_extra_garment.cpp secondary_extra_tail.cpp
    secondary_frame.cpp secondary_local_strip.cpp secondary_ordinary_host.cpp secondary_pose.cpp secondary_value.cpp
    generated/secondary_solver_0.cpp generated/secondary_solver_1.cpp
    generated/secondary_solver_2.cpp generated/secondary_solver_3.cpp
    generated/secondary_solver_4.cpp generated/secondary_solver_5.cpp
    generated/secondary_solver_6.cpp generated/secondary_solver_7.cpp
    wardrobe.cpp session.cpp window.cpp)
target_link_libraries(iaspal_game PUBLIC nlohmann_json::nlohmann_json)
target_compile_features(iaspal_game PUBLIC cxx_std_17)
target_include_directories(iaspal_game PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
set_target_properties(iaspal_game PROPERTIES POSITION_INDEPENDENT_CODE ON)
if(MSVC)
    target_compile_options(iaspal_game PUBLIC /utf-8 PRIVATE /EHsc /fp:strict)
else()
    target_compile_options(iaspal_game PRIVATE -ffp-contract=off)
endif()

if(IASPAL_UE4SS_MOD)
    if(NOT WIN32 OR NOT TARGET UE4SS OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
        message(FATAL_ERROR "IASPAL_UE4SS_MOD requires Win64 and the official UE4SS 4.0.0 UE4SS target.")
    endif()
    add_library(IASPalNative SHARED mod.cpp engine.cpp ue_game.cpp window_ue.cpp)
    target_link_libraries(IASPalNative PRIVATE iaspal_game UE4SS user32)
    target_compile_features(IASPalNative PRIVATE cxx_std_23)
    set_target_properties(IASPalNative PROPERTIES PREFIX "")
    install(TARGETS IASPalNative RUNTIME DESTINATION runtime COMPONENT iaspal-native)
endif()

if(BUILD_TESTING AND CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
    foreach(name IN ITEMS pose physics wardrobe session)
        add_executable(iaspal_test_${name} "../../tests/cpp/test_${name}.cpp")
        target_link_libraries(iaspal_test_${name} PRIVATE iaspal_game)
        add_test(NAME ${name} COMMAND iaspal_test_${name})
    endforeach()
    add_executable(iaspal_test_window tests/window.cpp)
    target_link_libraries(iaspal_test_window PRIVATE iaspal_game)
    add_test(NAME window COMMAND iaspal_test_window)
    foreach(name IN ITEMS pose physics wardrobe session window)
        if(MSVC)
            target_compile_options(iaspal_test_${name} PRIVATE /UNDEBUG)
        else()
            target_compile_options(iaspal_test_${name} PRIVATE -UNDEBUG)
        endif()
    endforeach()
endif()
