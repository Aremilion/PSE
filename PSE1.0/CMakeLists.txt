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

        # unit tests
        tests/Unittests/Participation_test.cpp
        tests/Unittests/Meeting_test.cpp
        tests/Unittests/Room_test.cpp
        tests/Unittests/Systemdata_test.cpp
        tests/Unittests/CateringTest.cpp
        tests/Unittests/OutputManagerUnitTest.cpp
        tests/Unittests/WriteReportUnitTest.cpp

        # integration tests
        tests/Integrationtest/MeetingIntegrationTest.cpp
        tests/Integrationtest/RoomIntergationtest.cpp
        tests/Integrationtest/SystemDataIntergationTest.cpp
        tests/Integrationtest/XMLReaderIntegrationTest.cpp
        tests/Integrationtest/WriteReportIntegrationTest.cpp
        tests/Integrationtest/OutputManagerIntegrationTest.cpp

        # output tests
        tests/OutputManagerOutputTest.cpp

        # helpers
        tests/Unittests/HelperFunctie_test.cpp
        tests/Unittests/Renovation_test.cpp
        tests/Unittests/Campus_test.cpp
        tests/Unittests/Building_test.cpp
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
# TEST DATA / OUTPUT DIRS
# =========================
# Tests draaien vanuit de build directory en gebruiken relatieve paden zoals
# "expectedOutput/..." en "actualOutput/...". We kopieren de expected files
# uit de source tree en zorgen dat de output mappen bestaan.
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/actualOutput)
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/test_output)
file(COPY ${CMAKE_SOURCE_DIR}/tests/expectedOutput
     DESTINATION ${CMAKE_BINARY_DIR})
#file(COPY ${CMAKE_SOURCE_DIR}/tests/test_expected
    #DESTINATION ${CMAKE_BINARY_DIR})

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