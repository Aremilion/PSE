# AI-bijdrage: logging-systeem opgekuist

**Gegenereerd door:** Claude (Anthropic AI-assistent), via Cowork
**Datum:** 27/08/2026

Deze wijziging is (grotendeels) door AI geschreven, op vraag van en in overleg met de
projectleden. Deze file dient als bronvermelding zodat duidelijk is welk deel van de
codebase door AI werd opgesteld.

## Wat werd er gevraagd

1. De testrun (`debug_target`) toonde naast de gtest-resultaten ook allerlei
   `[INFO]`/`[WARNING]`/`[ERROR]`-regels in de terminal. Enkel de gtest-output mocht
   nog verschijnen.
2. Die berichten mochten niet zomaar verdwijnen: ze moesten terechtkomen in een nieuwe
   map `latest-messages/`, opgesplitst per component (`xmlreader`, `meetings`) én per
   niveau (`info`/`warning`/`error`), telkens overschreven met enkel de laatste run.
3. Bij een release-run (`release_target`) moest de output wél nog gewoon op de console
   verschijnen, naast dezelfde bestanden.

## Wat er is aangepast

- **Nieuwe klassen** in `Code/output/`:
  - `CategorizedMessageLogger` — kernlogica: schrijft een bericht naar
    `<component>_info.txt` / `_warning.txt` / `_error.txt` in een gegeven map;
    `resetFiles()` maakt deze eenmalig leeg per programma-run.
  - `CategorizedFileOutputDestination` — `OutputDestinationStrategy` die enkel naar deze
    bestanden schrijft (gebruikt tijdens tests, via `OutputManager`).
  - `CategorizedBothOutputDestination` — idem, maar schrijft ook naar de console
    (gebruikt tijdens de release-run).
  - `CategorizedOutputWriter` — `OutputWriter`-implementatie voor het
    meeting-verwerkingspad (`SystemData::processMeetings`), met een `alsoConsole`-vlag.
- **`tests/DEBUG_main.cpp`**: reset de `latest-messages`-bestanden éénmalig bij opstart
  en zet `OutputManager` voortaan op de bestand-only destination in plaats van
  `/dev/null`.
- **`Code/main.cpp`**: reset dezelfde bestanden éénmalig bij opstart en gebruikt de
  console+bestand-varianten, zodat release-gedrag ongewijzigd blijft.
- **`tests/Domain/MeetingIntegrationTest.cpp` en `Systemdata_test.cpp`**: hun
  `ConsoleOutputWriter`-lid vervangen door `CategorizedOutputWriter(..., "meetings", false)`.
- **`tests/InputTests/XMLReaderIntegrationTest.cpp`**: forceerde voorheen Console voor
  al zijn tests (nodig om `CaptureStdout()/CaptureStderr()` te laten werken), waardoor
  parse-meldingen alsnog op de terminal verschenen. Enkel de acht tests die de exacte
  tekst van een foutmelding verifiëren, schakelen nu nog tijdelijk naar Console
  (via een nieuwe helper `captureStderrDuringParse()`, die zowel stdout als stderr
  volledig opvangt); de overige tests loggen stil naar bestand.
- **`Code/output/ConsoleOutputDestination.cpp`**: expliciete `flush()` na elke write,
  zodat gebufferde output niet meer op een later, onverwacht moment (bv. bij een
  `EXPECT_DEATH`-fork) alsnog op de terminal kan verschijnen.
- **`CMakeLists.txt`** en **`Code/output/OutputPaths.h`**: nieuwe bronbestanden
  toegevoegd resp. `LATEST_MESSAGES_DIR` gedefinieerd.
- Contracts (`REQUIRE`/`ENSURE`, in lijn met de rest van de codebase) toegevoegd aan de
  nieuwe klassen, met bijhorende `@pre`/`@post`-Doxygen-tags.

## Verificatie

Alle gewijzigde en nieuwe bestanden werden lokaal gecompileerd (g++, C++20, `-Wall
-Werror`) en de release-flow werd effectief uitgevoerd om te bevestigen dat
`latest-messages/` correct wordt aangemaakt en gevuld, en dat de console-output
ongewijzigd blijft. Het volledige testproject kon niet end-to-end gelinkt worden in de
gebruikte omgeving (gtest-libraries zijn macOS-specifiek), maar elk testbestand werd wel
afzonderlijk succesvol gecompileerd tegen de echte gtest-headers.
