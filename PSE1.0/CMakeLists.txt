cmake_minimum_required(VERSION 3.10)
project(PSE1.0)
set(CMAKE_VERBOSE_MAKEFILE ON)
set(CMAKE_CXX_STANDARD 20)
# Remove the "-O2" flag if you have problems with the debugger.
set(CMAKE_CXX_FLAGS "-std=c++20 -Wall -Werror -O2")
set(CMAKE_EXE_LINKER_FLAGS -pthread)
# Set include dir
include_directories(./gtest/include)
# Set Library dir
link_directories(./gtest/lib)
# Set source files for RELEASE target
# Only add cpp files, no h files!
# Only add files with functionality here, no test files!
# Make sure the "main" function is in "main_release"!
set(RELEASE_SOURCE_FILES
        Room.cpp
        XMLparser/tinyxmlparser.cpp
        XMLparser/tinyxml.cpp
        XMLparser/tinystr.cpp
        XMLparser/tinyxmlerror.cpp
        Meeting.cpp
        Participation.cpp
        XMLReader.cpp
        SystemData.cpp
        Helperfunctie.cpp
        Campus.cpp
        Building.cpp
        Renovation.cpp
        main.cpp
        Campus.cpp
        Building.cpp
        Renovation.cpp

)

# Set source files for DEBUG target
# Only add cpp files, no h files!
# Make sure the "main" function is in "main_debug"!
set(DEBUG_SOURCE_FILES Room.cpp
        XMLparser/tinyxmlparser.cpp
        XMLparser/tinyxml.cpp
        XMLparser/tinystr.cpp
        XMLparser/tinyxmlerror.cpp
        Meeting.cpp
        Participation.cpp
        XMLReader.cpp
        SystemData.cpp
        tests/Participation_test.cpp
        tests/Meeting_test.cpp
        tests/Room_test.cpp
        tests/Systemdata_test.cpp
        Helperfunctie.cpp
        DesignByContract.h
        tests/DEBUG_main.cpp
        tests/HelperFunctie_test.cpp
        tests/XLMreader_test.cpp
        Building.cpp
        Building.h
        Campus.cpp
        Campus.h
        Renovation.cpp
        Renovation.h
        tests/Renovation_test.cpp
        tests/Campus_test.cpp
        tests/Building_test.cpp
        Catering.cpp
        Catering.h
        OutputManager.cpp
        OutputManager.h
        CO2Record.h
        OccupancyRecord.h
        CateringRecord.h
        CateringRecord.h
        WriteReport.cpp
        WriteReport.h
        tests/Integrationtest/MeetingIntegrationTest.cpp
        tests/Integrationtest/RoomIntergationtest.cpp

)
# Create RELEASE target
add_executable(release_target ${RELEASE_SOURCE_FILES}
        XMLparser/tinyxmlparser.cpp
        XMLparser/tinyxml.cpp
        XMLparser/tinystr.cpp
        XMLparser/tinyxmlerror.cpp
        Meeting.cpp
        Participation.cpp
        XMLReader.cpp
        SystemData.cpp
        OutputManager.cpp
        main.cpp
)
# Create DEBUG target
add_executable(debug_target ${DEBUG_SOURCE_FILES}
        XMLparser/tinyxmlparser.cpp
        XMLparser/tinyxml.cpp
        XMLparser/tinystr.cpp
        XMLparser/tinyxmlerror.cpp
        Meeting.cpp
        Participation.cpp
        XMLReader.cpp
        SystemData.cpp
        tests/Participation_test.cpp
        tests/Room_test.cpp
        tests/Systemdata_test.cpp
        Helperfunctie.cpp
        Helperfunctie.h
        DesignByContract.h
        tests/DEBUG_main.cpp
        tests/HelperFunctie_test.cpp
)
# Link library
target_link_libraries(debug_target gtest libgtest_main.a)

# Contract generator
add_executable(generate_contracts generate_contracts.cpp)
target_compile_features(generate_contracts PRIVATE cxx_std_20)

add_custom_target(contracts
        COMMAND doxygen docs/Doxyfile
        COMMAND generate_contracts ${CMAKE_SOURCE_DIR}
        DEPENDS generate_contracts
        COMMENT "Contracts genereren..."
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)


target_compile_definitions(debug_target PRIVATE
        TEST_XML_PATH=\"${CMAKE_SOURCE_DIR}/tests/XML-testfiles/\"
)