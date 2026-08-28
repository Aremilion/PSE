cmake_minimum_required(VERSION 3.10)
project(PSE1_0)

set(CMAKE_VERBOSE_MAKEFILE ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_FLAGS "-std=c++20 -Wall -Werror -O2")
set(CMAKE_EXE_LINKER_FLAGS "-pthread")

include_directories(./gtest/include)
include_directories(./Code)
include_directories(./Code/output)
link_directories(./gtest/lib)

# =========================
# CORE SOURCE FILES
# =========================

set(CORE_SOURCES
        Code/Room.cpp
        Code/Meeting.cpp
        Code/OnlineMeeting.cpp
        Code/PhysicalMeeting.cpp
        Code/PhysicalMeetingWithExternals.cpp
        Code/Participation.cpp
        Code/XMLReader.cpp
        Code/SystemData.cpp
        Code/HelperFunctie.cpp
        Code/Campus.cpp
        Code/Building.cpp
        Code/Renovation.cpp
        Code/Catering.cpp
        Code/output/OutputManager.cpp
        Code/output/WriteReport.cpp
        Code/output/TxtOutputWriter.cpp
        Code/output/HtmlOutputWriter.cpp
        Code/output/JsonOutputWriter.cpp
        Code/output/ConsoleOutputWriter.cpp
        Code/output/ConsoleOutputDestination.cpp
        Code/output/FileOutputDestination.cpp
        Code/output/BothOutputDestination.cpp
        Code/output/CategorizedMessageLogger.cpp
        Code/output/CategorizedFileOutputDestination.cpp
        Code/output/CategorizedBothOutputDestination.cpp
        Code/output/CategorizedOutputWriter.cpp

        Code/XMLparser/tinyxml.cpp
        Code/XMLparser/tinyxmlparser.cpp
        Code/XMLparser/tinyxmlerror.cpp
        Code/XMLparser/tinystr.cpp
)

# =========================
# RELEASE TARGET
# =========================

add_executable(release_target
        ${CORE_SOURCES}
        Code/main.cpp
)

# =========================
# TEST SOURCES
# =========================

set(TEST_SOURCES
        tests/DEBUG_main.cpp

        # domain tests
        tests/Domain/Building_test.cpp
        tests/Domain/Campus_test.cpp
        tests/Domain/CateringTest.cpp
        tests/Domain/HelperFunctie_test.cpp
        tests/Domain/Meeting_test.cpp
        tests/Domain/MeetingIntegrationTest.cpp
        tests/Domain/Participation_test.cpp
        tests/Domain/Renovation_test.cpp
        tests/Domain/Room_test.cpp
        tests/Domain/RoomIntergationtest.cpp
        tests/Domain/Systemdata_test.cpp

        # input tests (folder named InputTests to avoid a case-insensitive collision with tests/input/ on Windows)
        tests/InputTests/XMLReaderIntegrationTest.cpp
        tests/InputTests/XMLReaderUnitTest.cpp

        # output tests
        tests/Output/CategorizedOutputTest.cpp
        tests/Output/OutputManagerIntegrationTest.cpp
        tests/Output/OutputManagerOutputTest.cpp
        tests/Output/OutputManagerUnitTest.cpp
        tests/Output/SystemDataIntergationTest.cpp
        tests/Output/WriteReportIntegrationTest.cpp
        tests/Output/WriteReportUnitTest.cpp
)

# =========================
# DEBUG TARGET
# =========================

add_executable(debug_target
        ${CORE_SOURCES}
        ${TEST_SOURCES}
)

target_link_libraries(debug_target gtest gtest_main pthread)

# =========================
# TEST PATH DEFINE
# =========================

target_compile_definitions(debug_target PRIVATE
        TEST_XML_PATH=\"${CMAKE_SOURCE_DIR}/tests/input/\"
)

# =========================
# CONTRACT GENERATOR
# =========================

add_executable(generate_contracts Code/generate_contracts.cpp)
target_compile_features(generate_contracts PRIVATE cxx_std_20)

add_custom_target(contracts
        COMMAND doxygen Doxyfile
        COMMAND generate_contracts ${CMAKE_SOURCE_DIR}
        DEPENDS generate_contracts
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMENT "Contracts genereren..."
)