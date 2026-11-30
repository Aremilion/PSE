# PSE

Meeting planner for the University of Antwerp campuses, made together with Warre Beeckmans in our first year of computer science, for the course *Project Software Engineering* (2025-2026).

The program reads campuses, buildings, rooms, catering and meetings from an XML file, plans the meetings into rooms and writes reports about them.

## Features

- XML input with error and warning reporting for bad input (`PSE1.0/example.XML` shows the format)
- Online meetings, physical meetings and physical meetings with external guests
- Room planning per campus, including renovations that make rooms unavailable
- Reports for room status, catering costs and CO2, as `.txt`, `.html` and `.json`
- Design by Contract (`REQUIRE` / `ENSURE`) throughout the code
- Unit and integration tests with GoogleTest

## Build and run

The tests need GoogleTest in `PSE1.0/gtest/` (`include/` and `lib/`), as provided by the course.

```sh
cd PSE1.0
cmake -B build
cmake --build build
./build/release_target   # runs the program, reports go to releaseOutput/
./build/debug_target     # runs the tests
```

## AI use

Part of the logging system was written with Claude, at our request. `PSE1.0/AI-CHANGES.md` lists exactly what it changed.
