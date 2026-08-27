# Contracts Lists

Laatste versie: 27/08/2026

---

## BothOutputDestination.h

### BothOutputDestination(std::string filename)

---

### void write(OutputLevel level, const std::string &fullMessage) override

Schrijft een reeds geformatteerd bericht naar deze bestemming.

**parameters:**
- level: Het output niveau (bepaalt bv. cout vs cerr voor console).
- fullMessage: Het volledige, reeds geformatteerde bericht.

---

## Building.h

### Building(const string &name, const string &id, Campus *campus)

Constructor voor Building .

**parameters:**
- name: naam van het gebouw.
- id: De identifier van de Building .
- campus: de campus waar het gebouw zich plaatsvind.

**postcondities:**
- De aangemaakte Building moet valid zijn. ENSURE( isValid() , "Building should have valid data.");
- ENSURE(isValid()) - Building should have valid data.

---

### bool isValid() const

Deze functie controleert of de huidige Building geldig is.

**returns:** true als de Building valid is.

**precondities:**
- Alle Buildings hebben een niet lege naam.
- alle BUildings hebben een niet-lege identifier.
- alle Buildings hebben een niet-lege pointer nr de campus.

---

### const string & getName() const

Deze functie geeft de name van de Building terug.

**returns:** De naam als string.

**precondities:**
- Building is valid.
- REQUIRE(isValid()) - Building must be valid to get its name.

---

### const string & getIdentifier() const

Deze functie geeft de identifier van de Building terug.

**returns:** De identifier als string.

**precondities:**
- Building is valid.
- REQUIRE(isValid()) - Building must be valid to get its identifier.

---

### Campus * getCampus() const

Deze functie geeft de campus van de Building terug.

**returns:** De campus als pointer.

**precondities:**
- Building is valid.
- REQUIRE(isValid()) - Building must be valid to get its campus.

---

## Campus.h

### Campus(const string &name, const string &id)

Constructor voor Campus .

**parameters:**
- name: naam van de Campus .
- id: De identifier van de Campus .

**postcondities:**
- De aangemaakte Campus moet valid zijn. ENSURE( isValid() , "Campus should have valid data.");
- ENSURE(isValid()) - Campus should have valid data.

---

### bool isValid() const

Deze functie controleert of de huidige Campus geldig is.

**returns:** true als de Campus valid is.

**precondities:**
- Alle Campussen hebben een niet lege naam.
- alle Campissen hebben een niet-lege identifier.

**postcondities:**
- Er is een valid Campus object.

---

### const string & getName() const

Deze functie geeft de naam van de Campus terug.

**returns:** De naam als string.

**precondities:**
- Campus is valid.
- REQUIRE(isValid()) - Campus must be valid to get its name.

---

### const string & getIdentifier() const

Deze functie geeft de identifier van de Campus terug.

**returns:** De identifier als string.

**precondities:**
- Campus is valid.
- REQUIRE(isValid()) - Campus must be valid to get its identifier.

---

### bool getCampusHasCatering() const

Deze functie geeft terug of de Campus catering heeft.

**returns:** true als de campus catering heeft, anders false.

**precondities:**
- Campus is valid.
- REQUIRE(isValid()) - Campus must be valid to get its catering flag.

---

### void setCampusHasCatering(bool value=true)

Deze functie zet de catering-flag van de Campus .

**parameters:**
- value: De nieuwe waarde voor de catering-flag (default true).

**precondities:**
- Campus is valid.
- REQUIRE(isValid()) - Campus must be valid before setting its catering flag.

**postcondities:**
- Campus blijft valid.
- campusHasCatering == value.
- ENSURE(isValid()) - Campus must remain valid after setting its catering flag.
- ENSURE(campusHasCatering == value) - Campus::setCampusHasCatering must set the catering flag to exactly the given value.

---

## CategorizedBothOutputDestination.h

### CategorizedBothOutputDestination(const std::string &dir, const std::string &component)

Maakt een destination aan die zowel naar console als naar per-niveau bestanden schrijft.

**parameters:**
- dir: Map waarin de bestanden terechtkomen.
- component: Naam van het onderdeel (bestandsprefix), bv. "xmlreader".

**precondities:**
- REQUIRE(!dir.empty(), "CategorizedBothOutputDestination requires a non-empty directory")
- REQUIRE(!component.empty(), "CategorizedBothOutputDestination requires a non-empty component name")

---

### void write(OutputLevel level, const std::string &fullMessage) override

Schrijft een reeds geformatteerd bericht weg naar de console én naar het bestand voor dit niveau.

**parameters:**
- level: Het output niveau (bepaalt bv. cout vs cerr, en welk bestand).
- fullMessage: Het volledige, reeds geformatteerde bericht.

---

## CategorizedFileOutputDestination.h

### CategorizedFileOutputDestination(const std::string &dir, const std::string &component)

Maakt een destination aan die enkel naar per-niveau bestanden schrijft.

**parameters:**
- dir: Map waarin de bestanden terechtkomen.
- component: Naam van het onderdeel (bestandsprefix), bv. "xmlreader".

**precondities:**
- REQUIRE(!dir.empty(), "CategorizedFileOutputDestination requires a non-empty directory")
- REQUIRE(!component.empty(), "CategorizedFileOutputDestination requires a non-empty component name")

---

### void write(OutputLevel level, const std::string &fullMessage) override

Schrijft een reeds geformatteerd bericht weg naar het bestand voor dit niveau.

**parameters:**
- level: Het output niveau (bepaalt welk bestand: info/warning/error).
- fullMessage: Het volledige, reeds geformatteerde bericht.

---

## CategorizedMessageLogger.h

### CategorizedMessageLogger(const std::string &dir, const std::string &component)

Maakt een logger aan voor het gegeven component in de gegeven map.

**parameters:**
- dir: Map waarin de bestanden terechtkomen (wordt aangemaakt indien nodig).
- component: Naam van het onderdeel, gebruikt als bestandsprefix.

**precondities:**
- REQUIRE(!dir.empty(), "CategorizedMessageLogger requires a non-empty directory")
- REQUIRE(!component.empty(), "CategorizedMessageLogger requires a non-empty component name")

**postcondities:**
- De drie bestandspaden (info/warning/error) zijn opgebouwd en niet leeg. ENSURE(!infoPath.empty() && !warningPath.empty() && !errorPath.empty(), "CategorizedMessageLogger must have non-empty file paths after construction.");

---

### void log(OutputLevel level, const std::string &fullMessage) const

Schrijft een reeds geformatteerd bericht naar het bestand dat bij het niveau hoort.

**parameters:**
- level: Het output niveau (bepaalt welk bestand: info/warning/error).
- fullMessage: Het volledige, reeds geformatteerde bericht.

---

### void resetFiles(const std::string &dir, const std::string &component)

Maakt de drie bestanden voor dit component leeg (bedoeld om één keer per programma-run opgeroepen te worden, zodat enkel de laatste run overblijft).

**parameters:**
- dir: Map waarin de bestanden staan (wordt aangemaakt indien nodig).
- component: Naam van het onderdeel, gebruikt als bestandsprefix.

**precondities:**
- REQUIRE(!dir.empty(), "CategorizedMessageLogger::resetFiles requires a non-empty directory")
- REQUIRE(!component.empty(), "CategorizedMessageLogger::resetFiles requires a non-empty component name")
- REQUIRE(!dir.empty()) - CategorizedMessageLogger::resetFiles requires a non-empty directory
- REQUIRE(!component.empty()) - CategorizedMessageLogger::resetFiles requires a non-empty component name

---

## CategorizedOutputWriter.h

### CategorizedOutputWriter(const std::string &dir, const std::string &component, bool alsoConsole)

Maakt een OutputWriter aan die proceslogging naar per-niveau bestanden schrijft.

**parameters:**
- dir: Map waarin de bestanden terechtkomen.
- component: Naam van het onderdeel (bestandsprefix), bv. "meetings".
- alsoConsole: Indien true wordt elk bericht ook naar de console geschreven.

**precondities:**
- REQUIRE(!dir.empty(), "CategorizedOutputWriter requires a non-empty directory")
- REQUIRE(!component.empty(), "CategorizedOutputWriter requires a non-empty component name")

---

### void writeStatus(const std::vector< Meeting * > &meetings, const std::vector< Room > &rooms, const std::vector< CO2Record > &co2Records) override

---

### void writeCO2(const std::vector< CO2Record > &co2Records) override

---

### void writeCatering(const std::vector< CateringRecord > &cateringRecords) override

---

### void print(OutputLevel level, const std::string &message) override

---

### void printOnlineMeetingProcessed(const std::string &meetingId, int totalCO2) override

---

### void printMeetingCannotBeScheduled(const std::string &meetingId, const std::string &roomId) override

---

### void printPhysicalMeetingScheduled(const std::string &meetingId, const std::string &roomId, int totalParticipants, int internalCount, int externalCount, int meetingCO2, double cateringCost, int totalCO2) override

---

## Catering.h

### Catering(const std::string &campusId, float co2)

Constructor voor Catering .

**parameters:**
- campusId: identifier van de Campus .
- co2: hoeveelheid CO2 uitstoot.

**postcondities:**
- De aangemaakte Catering moet valid zijn. ENSURE( isValid() , "Catering should have valid data.");

---

### bool isValid() const

Deze functie controleert of de huidige Catering geldig is.

**returns:** true als de Catering valid is.

**precondities:**
- alle Campissen hebben een niet-lege identifier.

**postcondities:**
- Er is een valid Catering object.

---

### const std::string & getCampusId() const

Deze functie geeft de naam van de CampusID terug.

**returns:** De naam als string.

**precondities:**
- Catering is valid.
- REQUIRE(isValid()) - Catering must be valid to get its campus ID.

---

### int getCO2() const

Deze functie geeft de CO2 uitstoot terug.

**returns:** De CO2 als CO2-object.

**precondities:**
- Catering is valid.
- REQUIRE(isValid()) - Catering must be valid to get its CO2 value.

---

## ConsoleOutputDestination.h

### void write(OutputLevel level, const std::string &fullMessage) override

Schrijft een reeds geformatteerd bericht naar deze bestemming.

**parameters:**
- level: Het output niveau (bepaalt bv. cout vs cerr voor console).
- fullMessage: Het volledige, reeds geformatteerde bericht.

---

## ConsoleOutputWriter.h

### void writeStatus(const std::vector< Meeting * > &meetings, const std::vector< Room > &rooms, const std::vector< CO2Record > &co2Records) override

---

### void writeCO2(const std::vector< CO2Record > &co2Records) override

---

### void writeCatering(const std::vector< CateringRecord > &cateringRecords) override

---

### void print(OutputLevel level, const std::string &message) override

---

### void printOnlineMeetingProcessed(const std::string &meetingId, int totalCO2) override

---

### void printMeetingCannotBeScheduled(const std::string &meetingId, const std::string &roomId) override

---

### void printPhysicalMeetingScheduled(const std::string &meetingId, const std::string &roomId, int totalParticipants, int internalCount, int externalCount, int meetingCO2, double cateringCost, int totalCO2) override

---

## FileOutputDestination.h

### FileOutputDestination(std::string filename)

Maakt een FileOutputDestination aan die naar het opgegeven bestand schrijft.

**parameters:**
- filename: Pad naar het doelbestand.

**precondities:**
- REQUIRE(!filename.empty(), "FileOutputDestination::FileOutputDestination requires a non-empty filename")

---

### void write(OutputLevel level, const std::string &fullMessage) override

Schrijft een reeds geformatteerd bericht naar deze bestemming.

**parameters:**
- level: Het output niveau (bepaalt bv. cout vs cerr voor console).
- fullMessage: Het volledige, reeds geformatteerde bericht.

---

## HelperFunctie.h

### bool isWhitespaceOnly(const std::string &s)

Check if a string contains only whitespace.

**parameters:**
- s: The string to check

**returns:** True if string is whitespace only, false otherwise

---

### std::string trim(const std::string &s)

Trim whitespace from both ends of a string.

**parameters:**
- s: The string to trim

**returns:** Trimmed string

---

### std::chrono::year_month_day createDate(int y, unsigned m, unsigned d)

Create a date from year, month, day.

**parameters:**
- y: Year
- m: Month (1-12)
- d: Day (1-31)

**returns:** A year_month_day object

---

### std::chrono::year_month_day createValidDate()

Create a valid test date.

**returns:** A valid year_month_day (2025-05-20)

---

### std::chrono::year_month_day createInvalidDate()

Create an invalid test date.

**returns:** An invalid year_month_day (2025-02-29)

---

### std::string ymd_to_dmy(std::chrono::year_month_day date)

Convert year_month_day to DD/MM/YYYY format.

**parameters:**
- date: The date to convert

**returns:** String in DD/MM/YYYY format

---

### bool DirectoryExists(const std::string &dirname)

Check if a directory exists.

**parameters:**
- dirname: The directory name to check

**returns:** True if directory exists, false otherwise

---

### bool FileExists(const std::string &filename)

Check if a file exists.

**parameters:**
- filename: The filename to check

**returns:** True if file exists, false otherwise

---

### bool FileIsEmpty(const std::string &filename)

Check if a file is empty.

**parameters:**
- filename: The filename to check

**returns:** True if file is empty, false otherwise

---

### bool FileCompare(const std::string &file1, const std::string &file2)

Compare two files byte-by-byte.

**parameters:**
- file1: Path to the first file
- file2: Path to the second file

**returns:** True if files are identical, false otherwise

---

## HtmlOutputWriter.h

### HtmlOutputWriter(const std::string &filename)

Maakt een HtmlOutputWriter aan die naar het opgegeven bestand schrijft.

**parameters:**
- filename: Pad naar het doelbestand.

**precondities:**
- REQUIRE(!filename.empty(), "HtmlOutputWriter::HtmlOutputWriter requires a non-empty filename")

---

### void writeStatus(const std::vector< Meeting * > &meetings, const std::vector< Room > &rooms, const std::vector< CO2Record > &co2Records) override

Schrijft het statusrapport (meetings, rooms, CO2) naar het bestand.

**parameters:**
- meetings: Alle meetings.
- rooms: Alle rooms.
- co2Records: Alle CO2-records.

**precondities:**
- REQUIRE(std::none_of(meetings.begin(), meetings.end(), [](const Meeting* m) { return m == nullptr; }), "HtmlOutputWriter::writeStatus meetings vector must not contain a null Meeting pointer")
- REQUIRE(std::none_of(meetings.begin(), meetings.end(), [](const Meeting* m) { return m == nullptr; })) - HtmlOutputWriter::writeStatus meetings vector must not contain a null Meeting pointer

---

### void writeCO2(const std::vector< CO2Record > &co2Records) override

---

### void writeCatering(const std::vector< CateringRecord > &cateringRecords) override

---

### void print(OutputLevel level, const std::string &message) override

---

### void printOnlineMeetingProcessed(const std::string &meetingId, int totalCO2) override

---

### void printMeetingCannotBeScheduled(const std::string &meetingId, const std::string &roomId) override

---

### void printPhysicalMeetingScheduled(const std::string &meetingId, const std::string &roomId, int totalParticipants, int internalCount, int externalCount, int meetingCO2, double cateringCost, int totalCO2) override

---

## JsonOutputWriter.h

### JsonOutputWriter(const std::string &filename)

Maakt een JsonOutputWriter aan die naar het opgegeven bestand schrijft.

**parameters:**
- filename: Pad naar het doelbestand.

**precondities:**
- REQUIRE(!filename.empty(), "JsonOutputWriter::JsonOutputWriter requires a non-empty filename")

---

### void writeStatus(const std::vector< Meeting * > &meetings, const std::vector< Room > &rooms, const std::vector< CO2Record > &co2Records) override

Schrijft het statusrapport (meetings, rooms, CO2) naar het bestand.

**parameters:**
- meetings: Alle meetings.
- rooms: Alle rooms.
- co2Records: Alle CO2-records.

**precondities:**
- REQUIRE(std::none_of(meetings.begin(), meetings.end(), [](const Meeting* m) { return m == nullptr; }), "JsonOutputWriter::writeStatus meetings vector must not contain a null Meeting pointer")
- REQUIRE(std::none_of(meetings.begin(), meetings.end(), [](const Meeting* m) { return m == nullptr; })) - JsonOutputWriter::writeStatus meetings vector must not contain a null Meeting pointer

---

### void writeCO2(const std::vector< CO2Record > &co2Records) override

---

### void writeCatering(const std::vector< CateringRecord > &cateringRecords) override

---

### void print(OutputLevel level, const std::string &message) override

---

### void printOnlineMeetingProcessed(const std::string &meetingId, int totalCO2) override

---

### void printMeetingCannotBeScheduled(const std::string &meetingId, const std::string &roomId) override

---

### void printPhysicalMeetingScheduled(const std::string &meetingId, const std::string &roomId, int totalParticipants, int internalCount, int externalCount, int meetingCO2, double cateringCost, int totalCO2) override

---

## Meeting.h

### ~Meeting()=default

---

### Meeting(const Meeting &)=delete

---

### Meeting & operator=(const Meeting &)=delete

---

### bool isValid() const

Controleert of het object geldig is volgens de businessregels.

**returns:** true indien geldig, anders false.

---

### bool properlyConstructed() const

Controleert of de constructor van dit object volledig is doorlopen.

**returns:** true indien het object properly constructed is (dus geen onvolledig- of net-verplaatst restje), anders false.

---

### std::string getLabel() const

Geeft de titel van de meeting terug.

**returns:** label van de meeting.

**precondities:**
- REQUIRE( properlyConstructed() , "Meeting::getLabel requires a properly constructed Meeting object")
- REQUIRE( isValid() , "Meeting must be valid to get its label")
- REQUIRE(isValid()) - Meeting must be valid to get its label

---

### std::string getIdentifier() const

Geeft de unieke identifier van de meeting terug.

**returns:** identifier string.

**precondities:**
- REQUIRE( properlyConstructed() , "Meeting::getIdentifier requires a properly constructed Meeting object")
- REQUIRE( isValid() , "Meeting must be valid to get its identifier")
- REQUIRE(properlyConstructed()) - Meeting::getIdentifier requires a properly constructed Meeting object
- REQUIRE(isValid()) - Meeting must be valid to get its identifier

---

### Room * getRoom() const

Geeft pointer naar de room terug.

**returns:** Room pointer (nullptr indien online).

**precondities:**
- REQUIRE( properlyConstructed() , "Meeting::getRoom requires a properly constructed Meeting object")
- REQUIRE( isValid() , "Meeting must be valid to get its room")
- REQUIRE(properlyConstructed()) - Meeting::getRoom requires a properly constructed Meeting object
- REQUIRE(isValid()) - Meeting must be valid to get its room

---

### std::string getRoomId() const

Geeft de room-ID terug (fallback voor logging/XML).

**returns:** room identifier string.

**precondities:**
- REQUIRE( properlyConstructed() , "Meeting::getRoomId requires a properly constructed Meeting object")
- REQUIRE( isValid() , "Meeting must be valid to get its room ID")
- REQUIRE(properlyConstructed()) - Meeting::getRoomId requires a properly constructed Meeting object
- REQUIRE(isValid()) - Meeting must be valid to get its room ID

---

### std::chrono::year_month_day getDate() const

Geeft de datum van de meeting terug.

**returns:** year_month_day datum.

**precondities:**
- REQUIRE( properlyConstructed() , "Meeting::getDate requires a properly constructed Meeting object")
- REQUIRE( isValid() , "Meeting must be valid to get its date")
- REQUIRE(properlyConstructed()) - Meeting::getDate requires a properly constructed Meeting object
- REQUIRE(isValid()) - Meeting must be valid to get its date

---

### bool getIsOnline() const

Controleert of de meeting online is.

**returns:** true indien online (base default: false).

---

### std::string getLocationLabel() const

Geeft een label voor de locatie van de meeting.

**returns:** "online" voor online meetings, anders de room identifier (of "unknown").

**precondities:**
- REQUIRE( properlyConstructed() , "Meeting::getLocationLabel requires a properly constructed Meeting object")
- REQUIRE( isValid() , "Meeting must be valid to get its location label")
- REQUIRE(properlyConstructed()) - Meeting::getLocationLabel requires a properly constructed Meeting object
- REQUIRE(isValid()) - Meeting must be valid to get its location label

---

### bool conflictsWith(const Meeting &other) const

Controleert of deze meeting een zaalconflict heeft met een andere meeting.

**parameters:**
- other: De meeting om mee te vergelijken.

**returns:** true als beide fysiek zijn, dezelfde zaal gebruiken en op dezelfde datum plaatsvinden.

**precondities:**
- REQUIRE( properlyConstructed() , "Meeting::conflictsWith requires a properly constructed Meeting object")
- REQUIRE( isValid() , "Meeting must be valid to check for conflicts")
- REQUIRE(other.properlyConstructed(), "Meeting::conflictsWith requires a properly constructed other Meeting object")
- REQUIRE(other.isValid(), "The other Meeting must be valid to check for conflicts")
- REQUIRE(properlyConstructed()) - Meeting::conflictsWith requires a properly constructed Meeting object
- REQUIRE(isValid()) - Meeting must be valid to check for conflicts
- REQUIRE(other.properlyConstructed()) - Meeting::conflictsWith requires a properly constructed other Meeting object
- REQUIRE(other.isValid()) - The other Meeting must be valid to check for conflicts

---

### bool getAllowsExternals() const

Controleert of externen toegelaten zijn.

**returns:** true indien externen mogen deelnemen (base default: false).

---

### bool getHasCatering() const

Geeft terug of catering aanwezig is.

**returns:** true indien catering actief is.

**precondities:**
- REQUIRE( properlyConstructed() , "Meeting::getHasCatering requires a properly constructed Meeting object")
- REQUIRE( isValid() , "Meeting must be valid to get its catering flag")
- REQUIRE(properlyConstructed()) - Meeting::getHasCatering requires a properly constructed Meeting object
- REQUIRE(isValid()) - Meeting must be valid to get its catering flag

---

### int getInternalCount() const

Aantal interne deelnemers.

**returns:** aantal interne participanten.

**precondities:**
- REQUIRE( properlyConstructed() , "Meeting::getInternalCount requires a properly constructed Meeting object")
- REQUIRE( isValid() , "Meeting must be valid to get its internal participant count")
- REQUIRE(properlyConstructed()) - Meeting::getInternalCount requires a properly constructed Meeting object
- REQUIRE(isValid()) - Meeting must be valid to get its internal participant count

---

### int getExternalCount() const

Aantal externe deelnemers.

**returns:** aantal externe participanten (base default: 0).

---

### int getTotalParticipants() const

Totaal aantal deelnemers.

**returns:** som van interne en externe deelnemers.

**precondities:**
- REQUIRE( properlyConstructed() , "Meeting::getTotalParticipants requires a properly constructed Meeting object")
- REQUIRE( isValid() , "Meeting must be valid to get its total participant count")
- REQUIRE(properlyConstructed()) - Meeting::getTotalParticipants requires a properly constructed Meeting object
- REQUIRE(isValid()) - Meeting must be valid to get its total participant count

---

### const std::vector< Participation > & getInternalParticipants() const

Geeft alle interne participanten terug.

**returns:** vector met interne participaties.

**precondities:**
- REQUIRE( properlyConstructed() , "Meeting::getInternalParticipants requires a properly constructed Meeting object")
- REQUIRE( isValid() , "Meeting must be valid to get its internal participants")
- REQUIRE(properlyConstructed()) - Meeting::getInternalParticipants requires a properly constructed Meeting object
- REQUIRE(isValid()) - Meeting must be valid to get its internal participants

---

### const std::vector< Participation > & getExternalParticipants() const

Geeft alle externe participanten terug.

**returns:** vector met externe participaties (base default: lege vector).

**precondities:**
- REQUIRE( properlyConstructed() , "Meeting::getExternalParticipants requires a properly constructed Meeting object")
- REQUIRE( isValid() , "Meeting must be valid to get its external participants")
- REQUIRE(properlyConstructed()) - Meeting::getExternalParticipants requires a properly constructed Meeting object
- REQUIRE(isValid()) - Meeting must be valid to get its external participants

---

### int getParticipationCount() const

Totaal aantal participaties.

**returns:** totaal aantal deelnemers.

**precondities:**
- REQUIRE( properlyConstructed() , "Meeting::getParticipationCount requires a properly constructed Meeting object")
- REQUIRE( isValid() , "Meeting must be valid to get its participation count")
- REQUIRE(properlyConstructed()) - Meeting::getParticipationCount requires a properly constructed Meeting object
- REQUIRE(isValid()) - Meeting must be valid to get its participation count

---

### bool hasParticipantNamed(const std::string &userName) const

Controleert of deze meeting al een deelnemer met deze gebruikersnaam heeft.

**parameters:**
- userName: De gebruikersnaam om op te zoeken.

**returns:** true als er al een interne of externe deelnemer met deze naam bestaat.

**precondities:**
- Meeting is properly constructed and valid.
- REQUIRE(properlyConstructed()) - Meeting::hasParticipantNamed requires a properly constructed Meeting object
- REQUIRE(isValid()) - Meeting must be valid to check participant names

---

### void setCateringTrue()

Activeert catering voor deze meeting.

**precondities:**
- REQUIRE( properlyConstructed() , "Meeting::setCateringTrue requires a properly constructed Meeting object")
- REQUIRE(!getIsOnline(), "Online meetings cannot have catering")
- REQUIRE(properlyConstructed()) - Meeting::setCateringTrue requires a properly constructed Meeting object
- REQUIRE(!getIsOnline()) - Online meetings cannot have catering

**postcondities:**
- ENSURE( properlyConstructed() , "Meeting::setCateringTrue must leave the Meeting properly constructed")
- ENSURE( isValid() , "Meeting must remain valid")
- ENSURE(properlyConstructed()) - Meeting::setCateringTrue must leave the Meeting properly constructed
- ENSURE(isValid()) - Meeting must remain valid

---

### void addParticipant(const Participation &p)

Voegt een participant toe aan de meeting.

**parameters:**
- p: De participatie die toegevoegd wordt.

**precondities:**
- REQUIRE( properlyConstructed() , "Meeting::addParticipant requires a properly constructed Meeting object")
- REQUIRE( isValid() , "Meeting must be valid")
- REQUIRE(!p.getIsExternal(), "External participants not allowed for this meeting type")
- REQUIRE(properlyConstructed()) - Meeting::addParticipant requires a properly constructed Meeting object
- REQUIRE(isValid()) - Meeting must be valid
- REQUIRE(!p.getIsExternal()) - External participants not allowed for this meeting type

**postcondities:**
- ENSURE( properlyConstructed() , "Meeting::addParticipant must leave the Meeting properly constructed")
- ENSURE( isValid() , "Meeting must remain valid")
- ENSURE(properlyConstructed()) - Meeting::addParticipant must leave the Meeting properly constructed
- ENSURE(isValid()) - Meeting must remain valid

---

### int calculateMeetingCO2() const =0

Berekent CO2-uitstoot van de meeting zelf.

**returns:** CO2 in gram.

---

### int calculateCateringCO2(const Catering *catering) const

Berekent CO2 van catering.

**parameters:**
- catering: Pointer naar cateringobject.

**returns:** CO2 in gram.

**precondities:**
- REQUIRE( properlyConstructed() , "Meeting::calculateCateringCO2 requires a properly constructed Meeting object")
- REQUIRE( isValid() , "Meeting must be valid to calculate catering CO2")
- REQUIRE(properlyConstructed()) - Meeting::calculateCateringCO2 requires a properly constructed Meeting object
- REQUIRE(isValid()) - Meeting must be valid to calculate catering CO2

---

### double calculateCateringCost() const

Berekent kost van catering.

**returns:** kost in euro.

**precondities:**
- REQUIRE( properlyConstructed() , "Meeting::calculateCateringCost requires a properly constructed Meeting object")
- REQUIRE( isValid() , "Meeting must be valid to calculate catering cost")
- REQUIRE(properlyConstructed()) - Meeting::calculateCateringCost requires a properly constructed Meeting object
- REQUIRE(isValid()) - Meeting must be valid to calculate catering cost

---

### struct CO2Record createCO2Record(const Catering *catering) const

Maakt een CO2 record aan voor rapportage.

**parameters:**
- catering: Pointer naar catering.

**returns:** CO2Record struct.

**precondities:**
- REQUIRE( properlyConstructed() , "Meeting::createCO2Record requires a properly constructed Meeting object")
- REQUIRE( isValid() , "Meeting must be valid to create a CO2 record")
- REQUIRE(properlyConstructed()) - Meeting::createCO2Record requires a properly constructed Meeting object
- REQUIRE(isValid()) - Meeting must be valid to create a CO2 record

---

### ProcessResult process(SystemData *systemData, std::unordered_set< std::string > &occupied, OutputWriter *out)=0

Verwerkt de meeting in het systeem.

**parameters:**
- systemData: Pointer naar het systeem.
- occupied: Set van reeds bezette ruimtes; wordt per referentie doorgegeven en gemuteerd, en blijft gedeeld over alle meetings binnen dezelfde SystemData::processMeetings() -run (zie PhysicalMeeting::process() en SystemData::processMeetings() voor de concrete gevolgen daarvan).
- out: OutputWriter voor proceslogging.

**returns:** ProcessResult met info of meeting verwijderd moet worden.

---

### std::unique_ptr< Meeting > create(const std::string &label, const std::string &id, Room *room, std::chrono::year_month_day date, bool isOnline, bool allowsExternals)

Fabrieksmethode die het juiste concrete meetingtype aanmaakt.

**parameters:**
- label: De naam van de meeting.
- id: De unieke identifier van de meeting.
- room: Pointer naar de bijhorende zaal (nullptr bij online meetings).
- date: Datum van de meeting.
- isOnline: true indien de meeting online moet zijn.
- allowsExternals: true indien de meeting (fysiek) externen moet toelaten.

**returns:** unique_ptr naar het aangemaakte concrete Meeting-object.

---

## OnlineMeeting.h

### OnlineMeeting(const std::string &label, const std::string &id, std::chrono::year_month_day date)

Constructor voor een OnlineMeeting .

**parameters:**
- label: De naam van de meeting.
- id: De unieke identifier van de meeting.
- date: Datum van de meeting.

**postcondities:**
- ENSURE( properlyConstructed() , "OnlineMeeting::OnlineMeeting must leave the object properly constructed")
- ENSURE( isValid() , "Meeting must be valid after construction.")

---

### bool isValid() const override

Controleert of het object geldig is volgens de businessregels.

**returns:** true indien geldig ( Meeting::isValid() en geen catering), anders false.

---

### bool getIsOnline() const override

Controleert of de meeting online is.

**returns:** true.

---

### int calculateMeetingCO2() const override

Berekent CO2-uitstoot van de meeting zelf.

**returns:** CO2 in gram.

**precondities:**
- REQUIRE( properlyConstructed() , "OnlineMeeting::calculateMeetingCO2 requires a properly constructed object")
- REQUIRE( isValid() , "OnlineMeeting must be valid to calculate its meeting CO2")
- REQUIRE(properlyConstructed()) - OnlineMeeting::calculateMeetingCO2 requires a properly constructed object
- REQUIRE(isValid()) - OnlineMeeting must be valid to calculate its meeting CO2

---

### ProcessResult process(SystemData *systemData, std::unordered_set< std::string > &occupied, OutputWriter *out) override

Verwerkt de meeting in het systeem.

**parameters:**
- systemData: Pointer naar het systeem.
- occupied: Set van reeds bezette ruimtes.
- out: OutputWriter voor proceslogging.

**returns:** ProcessResult met info of meeting verwijderd moet worden.

**precondities:**
- REQUIRE( properlyConstructed() , "OnlineMeeting::process requires a properly constructed object")
- REQUIRE( isValid() , "OnlineMeeting must be valid to be processed")
- REQUIRE(systemData != nullptr, "OnlineMeeting::process requires a non-null SystemData pointer")
- REQUIRE(out != nullptr, "OnlineMeeting::process requires a non-null OutputWriter pointer")
- REQUIRE(properlyConstructed()) - OnlineMeeting::process requires a properly constructed object
- REQUIRE(isValid()) - OnlineMeeting must be valid to be processed
- REQUIRE(systemData != nullptr) - OnlineMeeting::process requires a non-null SystemData pointer
- REQUIRE(out != nullptr) - OnlineMeeting::process requires a non-null OutputWriter pointer

**postcondities:**
- ENSURE( properlyConstructed() , "OnlineMeeting::process must leave the object properly constructed")
- ENSURE( isValid() , "OnlineMeeting must remain valid after being processed")
- ENSURE(!result.shouldRemove, "OnlineMeeting::process must never mark an online meeting for removal")
- ENSURE(systemData-> isValid() , "SystemData must remain valid after an online meeting has been fully processed")
- ENSURE(properlyConstructed()) - OnlineMeeting::process must leave the object properly constructed
- ENSURE(isValid()) - OnlineMeeting must remain valid after being processed
- ENSURE(!result.shouldRemove) - OnlineMeeting::process must never mark an online meeting for removal
- ENSURE(systemData->isValid()) - SystemData must remain valid after an online meeting has been fully processed

---

## OutputDestinationStrategy.h

### ~OutputDestinationStrategy()=default

---

### void write(OutputLevel level, const std::string &fullMessage)=0

Schrijft een reeds geformatteerd bericht naar deze bestemming.

**parameters:**
- level: Het output niveau (bepaalt bv. cout vs cerr voor console).
- fullMessage: Het volledige, reeds geformatteerde bericht.

---

## OutputManager.h

### OutputManager & getInstance()

Geeft het singleton-exemplaar van OutputManager terug.

**returns:** Referentie naar de OutputManager instantie.

---

### void setDestination(std::unique_ptr< OutputDestinationStrategy > destination)

Stelt de output bestemming in.

**parameters:**
- destination: De nieuwe bestemmingsstrategie (mag niet null zijn).

**precondities:**
- REQUIRE(destination != nullptr, "OutputDestinationStrategy passed to setDestination cannot be null")
- REQUIRE(destination != nullptr) - OutputDestinationStrategy passed to setDestination cannot be null

---

### void printOnlineMeetingProcessed(const std::string &meetingId, int totalCO2)

Drukt een online meeting af na verwerking.

**parameters:**
- meetingId: De identifier van de meeting.
- totalCO2: De totale CO2-uitstoot in grammen.

---

### void printMeetingCannotBeScheduled(const std::string &meetingId, const std::string &roomId)

Drukt een bericht af dat een fysieke meeting niet kan worden gepland.

**parameters:**
- meetingId: De identifier van de meeting.
- roomId: De identifier van de ruimte.

---

### void printPhysicalMeetingScheduled(const std::string &meetingId, const std::string &roomId, int totalParticipants, int internalCount, int externalCount, int meetingCO2, double cateringCost, int totalCO2)

Drukt een bericht af dat een fysieke meeting is gepland.

**parameters:**
- meetingId: De identifier van de meeting.
- roomId: De identifier van de ruimte.
- totalParticipants: Het totaal aantal deelnemers.
- internalCount: Het aantal interne deelnemers.
- externalCount: Het aantal externe deelnemers.
- meetingCO2: De CO2-uitstoot van de meeting zelf.
- cateringCost: De cateringkosten (0.0 als geen catering).
- totalCO2: De totale CO2-uitstoot.

---

### void print(OutputLevel level, const std::string &message)

Drukt een algemeen bericht af.

**parameters:**
- level: Het output niveau (INFO, WARNING, ERROR).
- message: Het bericht.

---

## OutputWriter.h

### ~OutputWriter()=default

---

### void writeStatus(const std::vector< Meeting * > &meetings, const std::vector< Room > &rooms, const std::vector< CO2Record > &co2Records)=0

---

### void writeCO2(const std::vector< CO2Record > &co2Records)=0

---

### void writeCatering(const std::vector< CateringRecord > &cateringRecords)=0

---

### void print(OutputLevel level, const std::string &message)=0

---

### void printOnlineMeetingProcessed(const std::string &meetingId, int totalCO2)=0

---

### void printMeetingCannotBeScheduled(const std::string &meetingId, const std::string &roomId)=0

---

### void printPhysicalMeetingScheduled(const std::string &meetingId, const std::string &roomId, int totalParticipants, int internalCount, int externalCount, int meetingCO2, double cateringCost, int totalCO2)=0

---

## Participation.h

### Participation()

Default constructor voor Participation .

**postcondities:**
- ENSURE( isValid() , "Participation default constructor was called without being followed by valid data; this is never expected in production and is treated as a contract violation.")
- ENSURE(isValid()) - All data for participation object should be valid.

---

### Participation(const string &meetingId, const string &userName, ParticipationType type)

Constructor voor Participation .

**parameters:**
- meetingId: De identifier van de meeting waaraan deelgenomen wordt.
- userName: De naam van de deelnemer.
- type: Het type deelnemer (Internal of External).

**postcondities:**
- De Participation moet valid zijn.
- ENSURE(isValid()) - All data for participation object should be valid.

---

### string getMeetingId() const

Deze functie geeft de meeting identifier van de Participation terug.

**returns:** De meeting identifier als string.

**precondities:**
- Participation is valid.
- REQUIRE(isValid()) - Meetingidentifier data should be valid.

---

### string getUserName() const

Deze functie geeft de gebruikersnaam van de Participation terug.

**returns:** De gebruikersnaam als string.

**precondities:**
- Participation is valid.
- REQUIRE(isValid()) - Username data should be valid.

---

### ParticipationType getType() const

Geeft het type deelnemer terug.

**returns:** ParticipationType (Internal of External).

**precondities:**
- Participation is valid.
- REQUIRE(isValid()) - Participation data should be valid.

---

### bool getIsExternal() const

Convenience: geeft true terug als de deelnemer extern is.

**returns:** bool of hij/zij extern is.

**precondities:**
- Participation is valid.
- REQUIRE(isValid()) - External data should be valid.

---

### bool isValid() const

Deze functie controleert of de Participation geldig is.

**returns:** true indien de Participation valid is, anders false.

**postcondities:**
- ENSURE(isValid()) - Participation default constructor was called without being followed by valid data; this is never expected in production and is treated as a contract violation.

---

## PhysicalMeeting.h

### PhysicalMeeting(const std::string &label, const std::string &id, Room *room, std::chrono::year_month_day date)

Constructor voor een PhysicalMeeting .

**parameters:**
- label: De naam van de meeting.
- id: De unieke identifier van de meeting.
- room: Pointer naar de bijhorende zaal.
- date: Datum van de meeting.

**postcondities:**
- ENSURE( properlyConstructed() , "PhysicalMeeting::PhysicalMeeting must leave the object properly constructed")
- ENSURE( isValid() , "Meeting must be valid after construction.")

---

### bool isValid() const override

Controleert of het object geldig is volgens de businessregels.

**returns:** true indien geldig ( Meeting::isValid() en een geldige room), anders false.

---

### int calculateMeetingCO2() const override

Berekent CO2-uitstoot van de meeting zelf.

**returns:** CO2 in gram.

**precondities:**
- REQUIRE( properlyConstructed() , "PhysicalMeeting::calculateMeetingCO2 requires a properly constructed object")
- REQUIRE( isValid() , "PhysicalMeeting must be valid to calculate its meeting CO2")
- REQUIRE(properlyConstructed()) - PhysicalMeeting::calculateMeetingCO2 requires a properly constructed object
- REQUIRE(isValid()) - PhysicalMeeting must be valid to calculate its meeting CO2

---

### ProcessResult process(SystemData *systemData, std::unordered_set< std::string > &occupied, OutputWriter *out) override

Verwerkt de meeting in het systeem.

**parameters:**
- systemData: Pointer naar het systeem.
- occupied: Set van reeds bezette ruimtes.
- out: OutputWriter voor proceslogging.

**returns:** ProcessResult met info of meeting verwijderd moet worden.

**precondities:**
- properlyConstructed() moet waar zijn.
- isValid() moet waar zijn.
- systemData mag niet nullptr zijn.
- out mag niet nullptr zijn.
- REQUIRE(properlyConstructed()) - PhysicalMeeting::process requires a properly constructed object
- REQUIRE(isValid()) - PhysicalMeeting must be valid to be processed
- REQUIRE(systemData != nullptr) - PhysicalMeeting::process requires a non-null SystemData pointer
- REQUIRE(out != nullptr) - PhysicalMeeting::process requires a non-null OutputWriter pointer

**postcondities:**
- De postconditie hangt af van het exit-pad: 'this' blijft steeds properlyConstructed() ; zonder toegewezen room wordt result.shouldRemove op true gezet ( isValid() wordt hier niet geëist, want die is per definitie false zonder room); als de room al bezet is blijft 'this' valid en wordt result.shouldRemove op true gezet; bij volledige verwerking blijft 'this' valid, blijft de room bezet voor deze datum, blijft systemData valid en wordt result.shouldRemove niet gezet.
- ENSURE(properlyConstructed()) - PhysicalMeeting::process must leave 'this' properly constructed even when no room is assigned
- ENSURE(result.shouldRemove) - PhysicalMeeting::process must flag a room-less meeting for removal
- ENSURE(properlyConstructed()) - PhysicalMeeting::process must leave 'this' properly constructed when its room is already occupied
- ENSURE(isValid()) - PhysicalMeeting must remain valid when rejected because its room is already occupied
- ENSURE(result.shouldRemove) - PhysicalMeeting::process must flag a meeting for removal when its room is already occupied
- ENSURE(properlyConstructed()) - PhysicalMeeting::process must leave 'this' properly constructed after full processing
- ENSURE(isValid()) - PhysicalMeeting must remain valid after full processing
- ENSURE(systemData->isValid()) - SystemData must remain valid after a physical meeting has been fully processed
- ENSURE(!result.shouldRemove) - PhysicalMeeting::process must not flag a fully processed meeting for removal

---

## PhysicalMeetingWithExternals.h

### PhysicalMeetingWithExternals(const std::string &label, const std::string &id, Room *room, std::chrono::year_month_day date)

Constructor voor een PhysicalMeetingWithExternals .

**parameters:**
- label: De naam van de meeting.
- id: De unieke identifier van de meeting.
- room: Pointer naar de bijhorende zaal.
- date: Datum van de meeting.

**postcondities:**
- ENSURE( properlyConstructed() , "PhysicalMeetingWithExternals::PhysicalMeetingWithExternals must leave the object properly constructed")
- ENSURE( isValid() , "Meeting must be valid after construction.")

---

### bool getAllowsExternals() const override

Controleert of externen toegelaten zijn.

**returns:** true.

---

### int getExternalCount() const override

Aantal externe deelnemers.

**returns:** aantal externe participanten.

**precondities:**
- REQUIRE( properlyConstructed() , "PhysicalMeetingWithExternals::getExternalCount requires a properly constructed object")
- REQUIRE( isValid() , "PhysicalMeetingWithExternals must be valid to get its external count")
- REQUIRE(properlyConstructed()) - PhysicalMeetingWithExternals::getExternalCount requires a properly constructed object
- REQUIRE(isValid()) - PhysicalMeetingWithExternals must be valid to get its external count

---

### const std::vector< Participation > & getExternalParticipants() const override

Geeft alle externe participanten terug.

**returns:** vector met externe participaties.

**precondities:**
- REQUIRE( properlyConstructed() , "PhysicalMeetingWithExternals::getExternalParticipants requires a properly constructed object")
- REQUIRE( isValid() , "PhysicalMeetingWithExternals must be valid to get its external participants")
- REQUIRE(properlyConstructed()) - PhysicalMeetingWithExternals::getExternalParticipants requires a properly constructed object
- REQUIRE(isValid()) - PhysicalMeetingWithExternals must be valid to get its external participants

---

### void addParticipant(const Participation &p) override

Voegt een participant toe aan de meeting.

**parameters:**
- p: De participatie die toegevoegd wordt (intern of extern).

**precondities:**
- REQUIRE( properlyConstructed() , "PhysicalMeetingWithExternals::addParticipant requires a properly constructed object")
- REQUIRE( isValid() , "Meeting must be valid")
- REQUIRE(properlyConstructed()) - PhysicalMeetingWithExternals::addParticipant requires a properly constructed object
- REQUIRE(isValid()) - Meeting must be valid

**postcondities:**
- ENSURE( properlyConstructed() , "PhysicalMeetingWithExternals::addParticipant must leave the object properly constructed")
- ENSURE( isValid() , "Meeting must remain valid")
- ENSURE(properlyConstructed()) - PhysicalMeetingWithExternals::addParticipant must leave the object properly constructed
- ENSURE(isValid()) - Meeting must remain valid

---

## Renovation.h

### Renovation(const string &roomId, chrono::year_month_day start, chrono::year_month_day end)

Constructor voor Renovation .

**parameters:**
- roomId: identifier van de kamer.
- start: startdatum van de renovatie.
- end: eindddatum van de renovatie

**postcondities:**
- De aangemaakte Renovation moet valid zijn. ENSURE( isValid() , "Renovations should have valid data.");
- ENSURE(isValid()) - Renovation should have valid data.

---

### bool isValid() const

Deze functie controleert of de huidige Renovation geldig is.

**returns:** true als de Renovation valid is.

**precondities:**
- Alle Renovation hebben een niet lege Roomid.
- alle einddata vallen na de begindatum.

---

### const string & getRoomId() const

Deze functie geeft de Roomid van de Renovation terug.

**returns:** De RoomID als string.

**precondities:**
- Renovation is valid.
- REQUIRE(isValid()) - Renovation must be valid to get room ID.

---

### chrono::year_month_day getStartDate() const

Deze functie geeft de startdatum van de Renovation terug.

**returns:** De startdatum als chrono::year_month_day.

**precondities:**
- Renovation is valid.
- REQUIRE(isValid()) - Renovation must be valid to get start date.

---

### chrono::year_month_day getEndDate() const

Deze functie geeft de einddatum van de Renovation terug.

**returns:** De einddatum als chrono::year_month_day.

**precondities:**
- Renovation is valid.
- REQUIRE(isValid()) - Renovation must be valid to get end date.

---

## Room.h

### Room(const string &name, const string &id, int capacity, Building *building, Campus *campus)

Constructor voor Room .

**parameters:**
- name: De naam van de Room .
- id: De identifier van de Room .
- capacity: De capaciteit van de Room .
- building: Wijzer naar het gebouw waar de Room zich bevindt.
- campus: Wijzer naar de campus waar de Room zich bevindt.

**postcondities:**
- De aangemaakte Room moet valid zijn.
- ENSURE(isValid()) - All rooms should have valid data.

---

### string getName() const

Geeft de naam van de Room terug.

**returns:** De naam als string.

**precondities:**
- isValid() moet waar zijn.
- REQUIRE(isValid()) - Room element should be valid to get a Room Name.

---

### string getIdentifier() const

Geeft de identifier van de Room terug.

**returns:** De identifier als string.

**precondities:**
- isValid() moet waar zijn.
- REQUIRE(isValid()) - Room element should be valid to get a Room Identifier.

---

### int getCapacity() const

Geeft de capaciteit van de Room terug.

**returns:** De capaciteit als integer.

**precondities:**
- isValid() moet waar zijn.
- REQUIRE(isValid()) - Room element should be valid to get a Room Capacity.

---

### Campus * getCampus() const

Geeft de campus van de Room terug.

**returns:** Wijzer naar de Campus .

**precondities:**
- isValid() moet waar zijn.
- REQUIRE(isValid()) - Room element needs to be valid to get the Campus.

---

### Building * getBuilding() const

Geeft het gebouw van de Room terug.

**returns:** Wijzer naar het Building .

**precondities:**
- isValid() moet waar zijn.
- REQUIRE(isValid()) - Room element needs to be valid to get the Building.

---

### void addRenovation(const Renovation &r)

Voegt een Renovation toe aan deze Room .

**parameters:**
- r: De Renovation om toe te voegen.

**precondities:**
- r.getRoomId() moet gelijk zijn aan de identifier van deze Room .
- isValid() moet waar zijn.
- REQUIRE(isValid()) - Room must be valid before adding a renovation.
- REQUIRE(r.getRoomId() == identifier) - Renovation must belong to this room.

---

### bool isUnderRenovation(chrono::year_month_day date) const

Controleert of deze Room in renovatie is op een gegeven datum.

**parameters:**
- date: De datum om te controleren.

**returns:** true als de Room in renovatie is op die datum, false anders.

**precondities:**
- isValid() moet waar zijn.
- REQUIRE(isValid()) - Room must be valid to check renovation status.

---

### bool isOccupied(const unordered_set< string > &occupiedRooms, chrono::year_month_day date) const

Controleert of de Room bezet is op basis van een set van bezette ruimtes.

**parameters:**
- occupiedRooms: Set van identifiers van bezette ruimtes, gecombineerd met een datum.
- date: De datum waarop de bezetting gecontroleerd wordt.

**returns:** true als deze Room op die datum bezet is, false anders.

**precondities:**
- isValid() moet waar zijn.
- date.ok() moet waar zijn (geldige kalenderdatum).
- REQUIRE(isValid()) - Room must be valid to check whether it is occupied.
- REQUIRE(date.ok()) - Room::isOccupied requires a valid (ok()) calendar date.

---

### void markOccupied(unordered_set< string > &occupiedRooms, chrono::year_month_day date) const

Markeert deze Room als bezet in de gegeven set.

**parameters:**
- occupiedRooms: Set van identifiers van bezette ruimtes, gecombineerd met een datum.
- date: De datum waarop de bezetting geregistreerd wordt.

**precondities:**
- isValid() moet waar zijn.
- date.ok() moet waar zijn (geldige kalenderdatum).
- REQUIRE(isValid()) - Room must be valid to be marked as occupied.
- REQUIRE(date.ok()) - Room::markOccupied requires a valid (ok()) calendar date.

**postcondities:**
- De Room blijft valid na het markeren als bezet.
- isOccupied(occupiedRooms, date) geeft true terug voor deze Room en datum.
- ENSURE(isValid()) - Room must remain valid after being marked as occupied.
- ENSURE(isOccupied(occupiedRooms, date)) - Room::markOccupied must result in isOccupied() returning true for this room and date.

---

### bool isValid() const

Controleert of de Room geldig is.

**returns:** true als de Room valid is, false anders.

---

## SystemData.h

### SystemData()

Constructor voor SystemData .

**precondities:**
- REQUIRE(other.properlyConstructed()) - SystemData move constructor requires a properly constructed source object
- REQUIRE(other.properlyConstructed()) - SystemData move assignment requires a properly constructed source object

**postcondities:**
- ENSURE( properlyConstructed() , "SystemData::SystemData must leave the object properly constructed")
- Het aangemaakte SystemData-object moet valid zijn.
- ENSURE(properlyConstructed()) - SystemData::SystemData must leave the object properly constructed
- ENSURE(isValid()) - A newly constructed SystemData should be empty and internally consistent.
- ENSURE(properlyConstructed()) - SystemData::SystemData(SystemData&&) must leave the object properly constructed
- ENSURE(properlyConstructed()) - SystemData::operator=(SystemData&&) must leave the object properly constructed

---

### SystemData(const SystemData &)=delete

Copy is niet toegestaan ( SystemData bezit meetings via unique_ptr).

**precondities:**
- REQUIRE(other.properlyConstructed()) - SystemData move constructor requires a properly constructed source object
- REQUIRE(other.properlyConstructed()) - SystemData move assignment requires a properly constructed source object

**postcondities:**
- ENSURE(properlyConstructed()) - SystemData::SystemData must leave the object properly constructed
- ENSURE(isValid()) - A newly constructed SystemData should be empty and internally consistent.
- ENSURE(properlyConstructed()) - SystemData::SystemData(SystemData&&) must leave the object properly constructed
- ENSURE(properlyConstructed()) - SystemData::operator=(SystemData&&) must leave the object properly constructed

---

### SystemData & operator=(const SystemData &)=delete

---

### SystemData(SystemData &&other) noexcept

Move-constructor; herstelt de properlyConstructed() -sentinel op de nieuwe locatie en markeert de bron expliciet als moved-from.

**precondities:**
- REQUIRE(other.properlyConstructed(), "SystemData move constructor requires a properly constructed source object")
- REQUIRE(other.properlyConstructed()) - SystemData move constructor requires a properly constructed source object
- REQUIRE(other.properlyConstructed()) - SystemData move assignment requires a properly constructed source object

**postcondities:**
- ENSURE( properlyConstructed() , "SystemData::SystemData(SystemData&&) must leave the object properly constructed")
- ENSURE(properlyConstructed()) - SystemData::SystemData must leave the object properly constructed
- ENSURE(isValid()) - A newly constructed SystemData should be empty and internally consistent.
- ENSURE(properlyConstructed()) - SystemData::SystemData(SystemData&&) must leave the object properly constructed
- ENSURE(properlyConstructed()) - SystemData::operator=(SystemData&&) must leave the object properly constructed

---

### SystemData & operator=(SystemData &&other) noexcept

Move-assignment; zelfde herstel van de sentinel als de move-constructor.

**precondities:**
- REQUIRE(other.properlyConstructed(), "SystemData move assignment requires a properly constructed source object")

**postcondities:**
- ENSURE( properlyConstructed() , "SystemData::operator=(SystemData&&) must leave the object properly constructed")

---

### bool isValid() const

Controleert de interne consistentie van het systeem.

**returns:** true als alle data (rooms, meetings, participants) geldig zijn.

---

### bool properlyConstructed() const

Controleert of de constructor van dit object volledig is doorlopen (en het dus geen net-verplaatst restje is).

**returns:** true indien properly constructed, anders false.

---

### void addCampus(const Campus &c)

Voegt een campus toe aan het systeem.

**parameters:**
- c: Campus die toegevoegd wordt.

**precondities:**
- REQUIRE( properlyConstructed() , "SystemData::addCampus requires a properly constructed SystemData object")
- REQUIRE( isValid() , "SystemData must be valid to add a campus")
- REQUIRE(properlyConstructed()) - SystemData::addCampus requires a properly constructed SystemData object
- REQUIRE(isValid()) - SystemData must be valid to add a campus

**postcondities:**
- ENSURE( properlyConstructed() , "SystemData::addCampus must leave the SystemData object properly constructed")
- ENSURE( isValid() , "SystemData must remain valid after adding a campus")
- ENSURE(properlyConstructed()) - SystemData::addCampus must leave the SystemData object properly constructed
- ENSURE(isValid()) - SystemData must remain valid after adding a campus

---

### Campus * findCampusById(const std::string &id) const

Zoekt een campus op basis van ID.

**parameters:**
- id: Campus identifier.

**returns:** Pointer naar Campus of nullptr indien niet gevonden.

**precondities:**
- REQUIRE( properlyConstructed() , "SystemData::findCampusById requires a properly constructed SystemData object")
- REQUIRE( isValid() , "SystemData must be valid to find a campus by ID")
- REQUIRE(properlyConstructed()) - SystemData::findCampusById requires a properly constructed SystemData object
- REQUIRE(isValid()) - SystemData must be valid to find a campus by ID

---

### Campus * findCampusByName(const std::string &name) const

Zoekt een campus op basis van naam.

**parameters:**
- name: Campus naam.

**returns:** Pointer naar Campus of nullptr.

**precondities:**
- REQUIRE( properlyConstructed() , "SystemData::findCampusByName requires a properly constructed SystemData object")
- REQUIRE( isValid() , "SystemData must be valid to find a campus by name")
- REQUIRE(properlyConstructed()) - SystemData::findCampusByName requires a properly constructed SystemData object
- REQUIRE(isValid()) - SystemData must be valid to find a campus by name

---

### void addBuilding(const Building &b)

Voegt een building toe aan het systeem.

**parameters:**
- b: Building object.

**precondities:**
- REQUIRE( properlyConstructed() , "SystemData::addBuilding requires a properly constructed SystemData object")
- REQUIRE( isValid() , "SystemData must be valid to add a building")
- REQUIRE(properlyConstructed()) - SystemData::addBuilding requires a properly constructed SystemData object
- REQUIRE(isValid()) - SystemData must be valid to add a building

**postcondities:**
- ENSURE( properlyConstructed() , "SystemData::addBuilding must leave the SystemData object properly constructed")
- ENSURE( isValid() , "SystemData must remain valid after adding a building")
- ENSURE(properlyConstructed()) - SystemData::addBuilding must leave the SystemData object properly constructed
- ENSURE(isValid()) - SystemData must remain valid after adding a building

---

### Building * findBuildingById(const std::string &id) const

Zoekt building op basis van ID.

**parameters:**
- id: Building identifier.

**returns:** Pointer naar Building of nullptr.

**precondities:**
- REQUIRE( properlyConstructed() , "SystemData::findBuildingById requires a properly constructed SystemData object")
- REQUIRE( isValid() , "SystemData must be valid to find a building by ID")
- REQUIRE(properlyConstructed()) - SystemData::findBuildingById requires a properly constructed SystemData object
- REQUIRE(isValid()) - SystemData must be valid to find a building by ID

---

### void addRoom(const Room &r)

Voegt een room toe.

**parameters:**
- r: Room object.

**precondities:**
- REQUIRE( properlyConstructed() , "SystemData::addRoom requires a properly constructed SystemData object")
- REQUIRE( isValid() , "SystemData must be valid to add a room")
- REQUIRE(properlyConstructed()) - SystemData::addRoom requires a properly constructed SystemData object
- REQUIRE(isValid()) - SystemData must be valid to add a room

**postcondities:**
- ENSURE( properlyConstructed() , "SystemData::addRoom must leave the SystemData object properly constructed")
- ENSURE( isValid() , "SystemData must remain valid after adding a room")
- ENSURE(properlyConstructed()) - SystemData::addRoom must leave the SystemData object properly constructed
- ENSURE(isValid()) - SystemData must remain valid after adding a room

---

### Room * findRoomById(const std::string &id) const

Zoekt room op basis van ID.

**parameters:**
- id: Room identifier.

**returns:** Pointer naar Room of nullptr.

**precondities:**
- REQUIRE( properlyConstructed() , "SystemData::findRoomById requires a properly constructed SystemData object")
- REQUIRE( isValid() , "SystemData must be valid to find a room by ID")
- REQUIRE(properlyConstructed()) - SystemData::findRoomById requires a properly constructed SystemData object
- REQUIRE(isValid()) - SystemData must be valid to find a room by ID

---

### void addMeeting(std::unique_ptr< Meeting > m)

Voegt een meeting toe aan het systeem.

**parameters:**
- m: unique_ptr naar het Meeting object (ownership wordt overgenomen).

**precondities:**
- REQUIRE(m != nullptr, "Meeting pointer cannot be null")
- REQUIRE(m-> isValid() , "Meeting must be valid")
- REQUIRE(!m->conflictsWith(existing), "Room is already booked on this date") — voor elke bestaande meeting
- REQUIRE( properlyConstructed() , "SystemData::addMeeting requires a properly constructed SystemData object")
- REQUIRE( isValid() , "SystemData must be valid to add a meeting")
- REQUIRE(properlyConstructed()) - SystemData::addMeeting requires a properly constructed SystemData object
- REQUIRE(isValid()) - SystemData must be valid to add a meeting
- REQUIRE(m != nullptr) - Meeting pointer cannot be null
- REQUIRE(m->isValid()) - Meeting must be valid
- REQUIRE(!m->conflictsWith(*existing)) - Room is already booked on this date

**postcondities:**
- ENSURE( properlyConstructed() , "SystemData::addMeeting must leave the SystemData object properly constructed")
- ENSURE( isValid() , "SystemData must remain valid after adding a meeting")
- ENSURE(properlyConstructed()) - SystemData::addMeeting must leave the SystemData object properly constructed
- ENSURE(isValid()) - SystemData must remain valid after adding a meeting

---

### Meeting * findMeetingById(const std::string &id) const

Zoekt meeting op basis van ID.

**parameters:**
- id: Meeting identifier.

**returns:** Pointer naar Meeting of nullptr.

**precondities:**
- REQUIRE( properlyConstructed() , "SystemData::findMeetingById requires a properly constructed SystemData object")
- REQUIRE( isValid() , "SystemData must be valid to find a meeting by ID")
- REQUIRE(properlyConstructed()) - SystemData::findMeetingById requires a properly constructed SystemData object
- REQUIRE(isValid()) - SystemData must be valid to find a meeting by ID

---

### bool hasConflictingMeeting(const Meeting &m) const

Controleert of de gegeven meeting conflicteert met een reeds toegevoegde meeting (zelfde room + datum) — laat XMLReader een conflict gracieus afwijzen in plaats van via addMeeting's REQUIRE te crashen.

**parameters:**
- m: De kandidaat-meeting.

**returns:** true als er een conflict is met een bestaande meeting.

**precondities:**
- REQUIRE( properlyConstructed() , "SystemData::hasConflictingMeeting requires a properly constructed SystemData object")
- REQUIRE( isValid() , "SystemData must be valid to check for a conflicting meeting")
- REQUIRE(m.properlyConstructed(), "SystemData::hasConflictingMeeting requires a properly constructed candidate Meeting")
- REQUIRE(m.isValid(), "SystemData::hasConflictingMeeting requires a valid candidate Meeting")
- REQUIRE(properlyConstructed()) - SystemData::hasConflictingMeeting requires a properly constructed SystemData object
- REQUIRE(isValid()) - SystemData must be valid to check for a conflicting meeting
- REQUIRE(m.properlyConstructed()) - SystemData::hasConflictingMeeting requires a properly constructed candidate Meeting
- REQUIRE(m.isValid()) - SystemData::hasConflictingMeeting requires a valid candidate Meeting

---

### void addParticipation(const Participation &p, Meeting &m)

Voegt een participatie toe aan een meeting.

**parameters:**
- p: Participation object.
- m: Meeting waarin de participatie wordt toegevoegd.

**precondities:**
- REQUIRE( properlyConstructed() , "SystemData::addParticipation requires a properly constructed SystemData object")
- REQUIRE( isValid() , "SystemData must be valid to add a participation")
- REQUIRE(p.isValid(), "Participation must be valid")
- REQUIRE(m.getTotalParticipants() + 1 <= room->getCapacity(), "Room capacity exceeded") — alleen voor fysieke meetings
- REQUIRE(properlyConstructed()) - SystemData::addParticipation requires a properly constructed SystemData object
- REQUIRE(isValid()) - SystemData must be valid to add a participation
- REQUIRE(p.isValid()) - Participation must be valid
- REQUIRE(m.getTotalParticipants() + 1 <= room->getCapacity()) - Room capacity exceeded

**postcondities:**
- ENSURE( properlyConstructed() , "SystemData::addParticipation must leave the SystemData object properly constructed")
- ENSURE( isValid() , "SystemData must remain valid after adding a participation")
- ENSURE(properlyConstructed()) - SystemData::addParticipation must leave the SystemData object properly constructed
- ENSURE(isValid()) - SystemData must remain valid after adding a participation

---

### void addCatering(const Catering &c, Campus *campus)

Voegt catering toe aan een campus.

**parameters:**
- c: Catering object.
- campus: Pointer naar bestaande campus.

**precondities:**
- REQUIRE( properlyConstructed() , "SystemData::addCatering requires a properly constructed SystemData object")
- REQUIRE( isValid() , "SystemData must be valid to add catering")
- REQUIRE(campus != nullptr, "Campus cannot be null")
- REQUIRE(properlyConstructed()) - SystemData::addCatering requires a properly constructed SystemData object
- REQUIRE(isValid()) - SystemData must be valid to add catering
- REQUIRE(campus != nullptr) - Campus cannot be null

**postcondities:**
- ENSURE( properlyConstructed() , "SystemData::addCatering must leave the SystemData object properly constructed")
- ENSURE( isValid() , "SystemData must remain valid after adding catering")
- ENSURE(properlyConstructed()) - SystemData::addCatering must leave the SystemData object properly constructed
- ENSURE(isValid()) - SystemData must remain valid after adding catering

---

### Catering * findCateringByCampus(const Campus &c) const

Zoekt catering op basis van campus.

**parameters:**
- c: Campus object.

**precondities:**
- REQUIRE( properlyConstructed() , "SystemData::findCateringByCampus requires a properly constructed SystemData object")
- REQUIRE( isValid() , "SystemData must be valid to find catering by campus")
- REQUIRE(properlyConstructed()) - SystemData::findCateringByCampus requires a properly constructed SystemData object
- REQUIRE(isValid()) - SystemData must be valid to find catering by campus

---

### Catering * findCateringByRoom(const std::string &roomId) const

Zoekt catering op basis van room ID.

**parameters:**
- roomId: string room-identifier.

**precondities:**
- REQUIRE( properlyConstructed() , "SystemData::findCateringByRoom requires a properly constructed SystemData object")
- REQUIRE( isValid() , "SystemData must be valid to find catering by room")
- REQUIRE(properlyConstructed()) - SystemData::findCateringByRoom requires a properly constructed SystemData object
- REQUIRE(isValid()) - SystemData must be valid to find catering by room

---

### void addRenovation(const Renovation &r)

Voegt renovatie toe aan een room.

**parameters:**
- r: Renovation object.

**precondities:**
- REQUIRE( properlyConstructed() , "SystemData::addRenovation requires a properly constructed SystemData object")
- REQUIRE( isValid() , "SystemData must be valid to add a renovation")
- REQUIRE(room != nullptr, "Room must exist") — room opgezocht via r.getRoomId()
- REQUIRE(properlyConstructed()) - SystemData::addRenovation requires a properly constructed SystemData object
- REQUIRE(isValid()) - SystemData must be valid to add a renovation
- REQUIRE(room != nullptr) - Room must exist

**postcondities:**
- ENSURE( properlyConstructed() , "SystemData::addRenovation must leave the SystemData object properly constructed")
- ENSURE( isValid() , "SystemData must remain valid after adding a renovation")
- ENSURE(properlyConstructed()) - SystemData::addRenovation must leave the SystemData object properly constructed
- ENSURE(isValid()) - SystemData must remain valid after adding a renovation

---

### void processMeetings(OutputWriter *out)

Verwerkt alle meetings (planning + CO2 berekening).

**parameters:**
- out: OutputWriter voor proceslogging.

**precondities:**
- REQUIRE( properlyConstructed() , "SystemData::processMeetings requires a properly constructed SystemData object")
- REQUIRE( isValid() , "Vectordata should be valid before processing.")
- REQUIRE(out != nullptr, "OutputWriter cannot be null")
- REQUIRE(properlyConstructed()) - SystemData::processMeetings requires a properly constructed SystemData object
- REQUIRE(isValid()) - Vectordata should be valid before processing.
- REQUIRE(out != nullptr) - OutputWriter cannot be null

**postcondities:**
- ENSURE( properlyConstructed() , "SystemData::processMeetings must leave the SystemData object properly constructed")
- ENSURE( isValid() , "SystemData must remain valid after processing all meetings")
- ENSURE(properlyConstructed()) - SystemData::processMeetings must leave the SystemData object properly constructed
- ENSURE(isValid()) - SystemData must remain valid after processing all meetings

---

### void addCO2Record(const CO2Record &rec)

Voegt CO2 record toe.

**parameters:**
- rec: CO2Record dat opgeslagen wordt.

**precondities:**
- REQUIRE( properlyConstructed() , "SystemData::addCO2Record requires a properly constructed SystemData object")
- REQUIRE( isValid() , "SystemData must be valid to add a CO2 record")
- REQUIRE(properlyConstructed()) - SystemData::addCO2Record requires a properly constructed SystemData object
- REQUIRE(isValid()) - SystemData must be valid to add a CO2 record

**postcondities:**
- ENSURE( properlyConstructed() , "SystemData::addCO2Record must leave the SystemData object properly constructed")
- ENSURE( isValid() , "SystemData must remain valid after adding a CO2 record")
- ENSURE(properlyConstructed()) - SystemData::addCO2Record must leave the SystemData object properly constructed
- ENSURE(isValid()) - SystemData must remain valid after adding a CO2 record

---

### const std::vector< CO2Record > & getCO2Records() const

**returns:** Alle CO2 records.

**precondities:**
- REQUIRE( properlyConstructed() , "SystemData::getCO2Records requires a properly constructed SystemData object")
- REQUIRE( isValid() , "SystemData must be valid to get its CO2 records")
- REQUIRE(properlyConstructed()) - SystemData::getCO2Records requires a properly constructed SystemData object
- REQUIRE(isValid()) - SystemData must be valid to get its CO2 records

---

### const std::vector< CateringRecord > & getCateringRecords() const

**returns:** Alle Catering records.

**precondities:**
- REQUIRE( properlyConstructed() , "SystemData::getCateringRecords requires a properly constructed SystemData object")
- REQUIRE( isValid() , "SystemData must be valid to get its catering records")
- REQUIRE(properlyConstructed()) - SystemData::getCateringRecords requires a properly constructed SystemData object
- REQUIRE(isValid()) - SystemData must be valid to get its catering records

---

### int getTotalCO2Emissions() const

**returns:** Totale CO2 uitstoot van alle meetings.

**precondities:**
- REQUIRE( properlyConstructed() , "SystemData::getTotalCO2Emissions requires a properly constructed SystemData object")
- REQUIRE( isValid() , "SystemData must be valid to get its total CO2 emissions")
- REQUIRE(properlyConstructed()) - SystemData::getTotalCO2Emissions requires a properly constructed SystemData object
- REQUIRE(isValid()) - SystemData must be valid to get its total CO2 emissions

---

### void addOccupancyRecord(const OccupancyRecord &rec)

Voegt occupancy record toe.

**parameters:**
- rec: Occupancyrecord dat toegevoegd wordt.

**precondities:**
- REQUIRE( properlyConstructed() , "SystemData::addOccupancyRecord requires a properly constructed SystemData object")
- REQUIRE( isValid() , "SystemData must be valid to add an occupancy record")
- REQUIRE(properlyConstructed()) - SystemData::addOccupancyRecord requires a properly constructed SystemData object
- REQUIRE(isValid()) - SystemData must be valid to add an occupancy record

**postcondities:**
- ENSURE( properlyConstructed() , "SystemData::addOccupancyRecord must leave the SystemData object properly constructed")
- ENSURE( isValid() , "SystemData must remain valid after adding an occupancy record")
- ENSURE(properlyConstructed()) - SystemData::addOccupancyRecord must leave the SystemData object properly constructed
- ENSURE(isValid()) - SystemData must remain valid after adding an occupancy record

---

### const std::vector< OccupancyRecord > & getOccupancyRecords() const

**returns:** Alle occupancy records.

**precondities:**
- REQUIRE( properlyConstructed() , "SystemData::getOccupancyRecords requires a properly constructed SystemData object")
- REQUIRE( isValid() , "SystemData must be valid to get its occupancy records")
- REQUIRE(properlyConstructed()) - SystemData::getOccupancyRecords requires a properly constructed SystemData object
- REQUIRE(isValid()) - SystemData must be valid to get its occupancy records

---

### double getOccupancyRate(const Meeting &m) const

**parameters:**
- m: een meeting object vanwelke de ratio berekent word.

**returns:** Alle occupancy rate van 1 meeting.

**precondities:**
- REQUIRE( properlyConstructed() , "SystemData::getOccupancyRate requires a properly constructed SystemData object")
- REQUIRE( isValid() , "SystemData must be valid to compute an occupancy rate")
- REQUIRE(m.getRoom() != nullptr, "SystemData::getOccupancyRate requires a meeting with a non-null room; online meetings have no occupancy rate")
- REQUIRE(properlyConstructed()) - SystemData::getOccupancyRate requires a properly constructed SystemData object
- REQUIRE(isValid()) - SystemData must be valid to compute an occupancy rate
- REQUIRE(m.getRoom() != nullptr) - SystemData::getOccupancyRate requires a meeting with a non-null room; online meetings have no occupancy rate

---

### void addCateringRecord(const CateringRecord &rec)

Voegt catering record toe.

**parameters:**
- rec: Cateringrecord dat toegevoegd wordt.

**precondities:**
- REQUIRE( properlyConstructed() , "SystemData::addCateringRecord requires a properly constructed SystemData object")
- REQUIRE( isValid() , "SystemData must be valid to add a catering record")
- REQUIRE(properlyConstructed()) - SystemData::addCateringRecord requires a properly constructed SystemData object
- REQUIRE(isValid()) - SystemData must be valid to add a catering record

**postcondities:**
- ENSURE( properlyConstructed() , "SystemData::addCateringRecord must leave the SystemData object properly constructed")
- ENSURE( isValid() , "SystemData must remain valid after adding a catering record")
- ENSURE(properlyConstructed()) - SystemData::addCateringRecord must leave the SystemData object properly constructed
- ENSURE(isValid()) - SystemData must remain valid after adding a catering record

---

### bool writeStatusReport(OutputWriter *output)

Schrijft statusrapport via de meegegeven writer.

**parameters:**
- output: Niet-null pointer naar de gewenste OutputWriter .

**returns:** true indien output niet null is.

**precondities:**
- REQUIRE(output != nullptr, "OutputWriter cannot be null")
- REQUIRE(output != nullptr) - OutputWriter cannot be null

---

### bool writeCateringFile(OutputWriter *output)

Schrijft cateringdata via de meegegeven writer.

**parameters:**
- output: Niet-null pointer naar de gewenste OutputWriter .

**returns:** true indien output niet null is.

**precondities:**
- REQUIRE(output != nullptr, "OutputWriter cannot be null")
- REQUIRE(output != nullptr) - OutputWriter cannot be null

---

### bool writeCO2File(OutputWriter *output)

Schrijft CO2-data via de meegegeven writer.

**parameters:**
- output: Niet-null pointer naar de gewenste OutputWriter .

**returns:** true indien output niet null is.

**precondities:**
- REQUIRE(output != nullptr, "OutputWriter cannot be null")
- REQUIRE(output != nullptr) - OutputWriter cannot be null

---

## TxtOutputWriter.h

### TxtOutputWriter(const std::string &filename)

Maakt een TxtOutputWriter aan die naar het opgegeven bestand schrijft.

**parameters:**
- filename: Pad naar het doelbestand.

**precondities:**
- REQUIRE(!filename.empty(), "TxtOutputWriter::TxtOutputWriter requires a non-empty filename")

---

### void writeStatus(const std::vector< Meeting * > &meetings, const std::vector< Room > &rooms, const std::vector< CO2Record > &co2Records) override

Schrijft het statusrapport (meetings, rooms, CO2) naar het bestand.

**parameters:**
- meetings: Alle meetings.
- rooms: Alle rooms.
- co2Records: Alle CO2-records.

**precondities:**
- REQUIRE(std::none_of(meetings.begin(), meetings.end(), [](const Meeting* m) { return m == nullptr; }), "TxtOutputWriter::writeStatus meetings vector must not contain a null Meeting pointer")
- REQUIRE(std::none_of(meetings.begin(), meetings.end(), [](const Meeting* m) { return m == nullptr; })) - TxtOutputWriter::writeStatus meetings vector must not contain a null Meeting pointer

---

### void writeCO2(const std::vector< CO2Record > &co2Records) override

---

### void writeCatering(const std::vector< CateringRecord > &cateringRecords) override

---

### void print(OutputLevel level, const std::string &message) override

---

### void printOnlineMeetingProcessed(const std::string &meetingId, int totalCO2) override

---

### void printMeetingCannotBeScheduled(const std::string &meetingId, const std::string &roomId) override

---

### void printPhysicalMeetingScheduled(const std::string &meetingId, const std::string &roomId, int totalParticipants, int internalCount, int externalCount, int meetingCO2, double cateringCost, int totalCO2) override

---

## WriteReport.h

### bool writeStatusReport(const std::vector< Meeting * > &meetings, const std::vector< Room > &rooms, const std::vector< CO2Record > &co2Records, OutputWriter *output) const

Schrijft een statusrapport via de meegegeven writer.

**parameters:**
- meetings: Alle meetings.
- rooms: Alle rooms.
- co2Records: Alle CO2-records.
- output: Niet-null pointer naar de gewenste OutputWriter .

**returns:** true als output niet null is.

**precondities:**
- REQUIRE(output != nullptr, "OutputWriter cannot be null")
- REQUIRE(output != nullptr) - OutputWriter cannot be null

---

### bool writeCO2Report(const std::vector< CO2Record > &co2Records, OutputWriter *output) const

Schrijft een CO2-rapport via de meegegeven writer.

**parameters:**
- co2Records: Alle CO2-records.
- output: Niet-null pointer naar de gewenste OutputWriter .

**returns:** true als output niet null is.

**precondities:**
- REQUIRE(output != nullptr, "OutputWriter cannot be null")
- REQUIRE(output != nullptr) - OutputWriter cannot be null

---

### bool writeCateringReport(const std::vector< CateringRecord > &cateringRecords, OutputWriter *output) const

Schrijft een cateringrapport via de meegegeven writer.

**parameters:**
- cateringRecords: Alle catering-records.
- output: Niet-null pointer naar de gewenste OutputWriter .

**returns:** true als output niet null is.

**precondities:**
- REQUIRE(output != nullptr, "OutputWriter cannot be null")
- REQUIRE(output != nullptr) - OutputWriter cannot be null

---

## XMLReader.h

### bool parseFile(const string &filename, SystemData &system)

Deze functie parsed een XML-bestand en vult het systeem met de ingelezen data.

**parameters:**
- filename: De naam van het te parsen XML-bestand.
- system: De SystemData instantie die gevuld wordt met de ingelezen data.

**returns:** true als het bestand succesvol geparsed werd, false bij een fout.

**precondities:**
- REQUIRE(system.properlyConstructed(), "XMLReader::parseFile requires a properly constructed SystemData object") — dit is het enige precondition van dit bestand: het gaat over de caller-gecontroleerde bestemming, niet over de inhoud van het (niet-vertrouwde) XML-bestand zelf.
- REQUIRE(system.properlyConstructed()) - XMLReader::parseFile requires a properly constructed SystemData object

**zie ook:** SystemData

---

### std::chrono::year_month_day parseDate(const string &DateString)

Deze functie parsed een datumstring naar een object met type std::chrono::year_month_day.

**parameters:**
- DateString: De datum als string in "yyyy-mm-dd" formaat.

**returns:** De datum als std::chrono::year_month_day.

---

