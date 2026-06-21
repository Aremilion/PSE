# Contracts Lists

Laatste versie: 21/06/2026

---

## Building.h

### Building(const string &name, const string &id, Campus *campus)

Constructor voor Building .

**parameters:**
- name: naam van het gebouw.
- id: De identifier van de Building .
- campus: de campus waar het gebouw zich plaatsvind.

**precondities:**
- REQUIRE(isValid()) - Room element needs to be valid to get the Building.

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
- REQUIRE(isValid()) - Room element should be valid to get a Room Name.

---

### const string & getIdentifier() const

Deze functie geeft de identifier van de Building terug.

**returns:** De identifier als string.

**precondities:**
- Building is valid.
- REQUIRE(isValid()) - Room element should be valid to get a Room Identifier.

---

### Campus * getCampus() const

Deze functie geeft de campus van de Building terug.

**returns:** De campus als pointer.

**precondities:**
- Building is valid.
- REQUIRE(isValid()) - Room element needs to be valid to get the Campus.

---

## Campus.h

### Campus(const string &name, const string &id)

Constructor voor Campus .

**parameters:**
- name: naam van de Campus .
- id: De identifier van de Campus .

**precondities:**
- REQUIRE(isValid()) - Room element needs to be valid to get the Campus.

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
- REQUIRE(isValid()) - Room element should be valid to get a Room Name.

---

### const string & getIdentifier() const

Deze functie geeft de identifier van de Campus terug.

**returns:** De identifier als string.

**precondities:**
- Campus is valid.
- REQUIRE(isValid()) - Room element should be valid to get a Room Identifier.

---

### bool getCampusHasCatering() const

Deze functie geeft terug of de Campus catering heeft.

**returns:** true als de campus catering heeft, anders false.

**precondities:**
- Campus is valid.

---

### void setCampusHasCatering(bool value=true)

Deze functie zet de catering-flag van de Campus .

**parameters:**
- value: De nieuwe waarde voor de catering-flag (default true).

**postcondities:**
- campusHasCatering == value.

---

## Catering.h

### Catering()

Constructor voor Catering .

**parameters:**
- campusId: identifier van de Campus .
- co2: hoeveelheid CO2 uitstoot.

**precondities:**
- REQUIRE(type != MeetingType::Online) - Online meetings cannot have catering
- REQUIRE(campus != nullptr) - Campus cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null

**postcondities:**
- De aangemaakte Catering moet valid zijn. ENSURE( isValid() , "Catering should have valid data.");
- ENSURE(isValid()) - Meeting must remain valid

---

### Catering(const std::string &campusId, float co2)

Constructor voor Catering .

**parameters:**
- campusId: identifier van de Campus .
- co2: hoeveelheid CO2 uitstoot.

**precondities:**
- REQUIRE(type != MeetingType::Online) - Online meetings cannot have catering
- REQUIRE(campus != nullptr) - Campus cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null

**postcondities:**
- De aangemaakte Catering moet valid zijn. ENSURE( isValid() , "Catering should have valid data.");
- ENSURE(isValid()) - Meeting must remain valid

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
- Campus is valid.

---

### int getCO2() const

Deze functie geeft de CO2 uitstoot terug.

**returns:** De CO2 als CO2-object.

**precondities:**
- Catering is valid.

---

## ConsoleOutputWriter.h

### void writeStatus(const std::vector< Meeting > &meetings, const std::vector< Room > &rooms, const std::vector< CO2Record > &co2Records) override

**precondities:**
- REQUIRE(output != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null

---

### void writeCO2(const std::vector< CO2Record > &co2Records) override

**precondities:**
- REQUIRE(output != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null

---

### void writeCatering(const std::vector< CateringRecord > &cateringRecords) override

**precondities:**
- REQUIRE(output != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null

---

### void print(OutputLevel level, const std::string &message) override

---

### void printOnlineMeetingProcessed(const std::string &meetingId, int totalCO2) override

---

### void printMeetingCannotBeScheduled(const std::string &meetingId, const std::string &roomId) override

---

### void printPhysicalMeetingScheduled(const std::string &meetingId, const std::string &roomId, int totalParticipants, int internalCount, int externalCount, int meetingCO2, double cateringCost, int totalCO2) override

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

---

### void writeStatus(const std::vector< Meeting > &meetings, const std::vector< Room > &rooms, const std::vector< CO2Record > &co2Records) override

**precondities:**
- REQUIRE(output != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null

---

### void writeCO2(const std::vector< CO2Record > &co2Records) override

**precondities:**
- REQUIRE(output != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null

---

### void writeCatering(const std::vector< CateringRecord > &cateringRecords) override

**precondities:**
- REQUIRE(output != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null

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

---

### void writeStatus(const std::vector< Meeting > &meetings, const std::vector< Room > &rooms, const std::vector< CO2Record > &co2Records) override

**precondities:**
- REQUIRE(output != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null

---

### void writeCO2(const std::vector< CO2Record > &co2Records) override

**precondities:**
- REQUIRE(output != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null

---

### void writeCatering(const std::vector< CateringRecord > &cateringRecords) override

**precondities:**
- REQUIRE(output != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null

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

### Meeting(const std::string &label, const std::string &id, Room *room, std::chrono::year_month_day date, MeetingType type)

Constructor voor een Meeting .

**parameters:**
- label: De naam van de meeting.
- id: De unieke identifier van de meeting.
- room: Pointer naar de bijhorende zaal (nullptr bij online meetings).
- date: Datum van de meeting.
- type: Type meeting (Online / Physical / PhysicalWithExternals).
- hasCatering: allows a meeting to gain acces to the campus catering

**precondities:**
- REQUIRE(type != MeetingType::Online) - Online meetings cannot have catering
- REQUIRE(isValid()) - Meeting must be valid
- REQUIRE(type == MeetingType::PhysicalWithExternals) - External participants not allowed
- REQUIRE(isValid()) - Meetingidentifier data should be valid.
- REQUIRE(m.isValid()) - Meeting must be valid
- REQUIRE(!m.conflictsWith(existing)) - Room is al geboekt op deze datum
- REQUIRE(isValid()) - Vectordata should be valid before processing.
- REQUIRE(out != nullptr) - OutputWriter cannot be null

**postcondities:**
- ENSURE(isValid()) - Meeting must remain valid
- ENSURE(isValid()) - Meeting must remain valid

---

### bool isValid() const

Controleert of het object geldig is volgens de businessregels.

**returns:** true indien geldig, anders false.

---

### std::string getLabel() const

Geeft de titel van de meeting terug.

**returns:** label van de meeting.

---

### std::string getIdentifier() const

Geeft de unieke identifier van de meeting terug.

**returns:** identifier string.

**precondities:**
- REQUIRE(isValid()) - Room element should be valid to get a Room Identifier.

---

### Room * getRoom() const

Geeft pointer naar de room terug.

**returns:** Room pointer (nullptr indien online).

**precondities:**
- REQUIRE(isValid()) - Renovation must be valid to get room ID.

---

### std::string getRoomId() const

Geeft de room-ID terug (fallback voor logging/XML).

**returns:** room identifier string.

**precondities:**
- REQUIRE(isValid()) - Renovation must be valid to get room ID.

---

### std::chrono::year_month_day getDate() const

Geeft de datum van de meeting terug.

**returns:** year_month_day datum.

---

### MeetingType getType() const

Geeft het type meeting terug.

**returns:** MeetingType enum.

**precondities:**
- REQUIRE(isValid()) - Participation data should be valid.

---

### bool getIsOnline() const

Controleert of de meeting online is.

**returns:** true indien online.

---

### std::string getLocationLabel() const

Geeft een label voor de locatie van de meeting.

**returns:** "online" voor online meetings, anders de room identifier (of "unknown").

---

### bool conflictsWith(const Meeting &other) const

Controleert of deze meeting een zaalconflict heeft met een andere meeting.

**parameters:**
- other: De meeting om mee te vergelijken.

**returns:** true als beide fysiek zijn, dezelfde zaal gebruiken en op dezelfde datum plaatsvinden.

---

### bool getAllowsExternals() const

Controleert of externen toegelaten zijn.

**returns:** true indien externen mogen deelnemen.

---

### bool getHasCatering() const

Geeft terug of catering aanwezig is.

**returns:** true indien catering actief is.

---

### int getInternalCount() const

Aantal interne deelnemers.

**returns:** aantal interne participanten.

---

### int getExternalCount() const

Aantal externe deelnemers.

**returns:** aantal externe participanten.

---

### int getTotalParticipants() const

Totaal aantal deelnemers.

**returns:** som van interne en externe deelnemers.

---

### const std::vector< Participation > & getInternalParticipants() const

Geeft alle interne participanten terug.

**returns:** vector met interne participaties.

---

### const std::vector< Participation > & getExternalParticipants() const

Geeft alle externe participanten terug.

**returns:** vector met externe participaties.

---

### int getParticipationCount() const

Totaal aantal participaties.

**returns:** totaal aantal deelnemers.

---

### void setCateringTrue()

Activeert catering voor deze meeting.

**precondities:**
- REQUIRE(type != MeetingType::Online) - Online meetings cannot have catering

**postcondities:**
- ENSURE(isValid()) - Meeting must remain valid

---

### void addParticipant(const Participation &p)

Voegt een participant toe aan de meeting.

**parameters:**
- p: De participatie die toegevoegd wordt.

**precondities:**
- REQUIRE(isValid()) - Meeting must be valid
- REQUIRE(type == MeetingType::PhysicalWithExternals) - External participants not allowed

**postcondities:**
- ENSURE(isValid()) - Meeting must remain valid

---

### int calculateMeetingCO2() const

Berekent CO2-uitstoot van de meeting zelf.

**returns:** CO2 in gram.

---

### int calculateCateringCO2(const Catering *catering) const

Berekent CO2 van catering.

**parameters:**
- catering: Pointer naar cateringobject.

**returns:** CO2 in gram.

---

### double calculateCateringCost() const

Berekent kost van catering.

**returns:** kost in euro.

---

### struct CO2Record createCO2Record(const Catering *catering) const

Maakt een CO2 record aan voor rapportage.

**parameters:**
- catering: Pointer naar catering.

**returns:** CO2Record struct.

---

### ProcessResult process(SystemData *systemData, std::unordered_set< std::string > &occupied, OutputWriter *out)

Verwerkt de meeting in het systeem.

**parameters:**
- systemData: Pointer naar het systeem.
- occupied: Set van reeds bezette ruimtes.
- out: OutputWriter voor proceslogging.

**returns:** ProcessResult met info of meeting verwijderd moet worden.

**precondities:**
- REQUIRE(isValid()) - Vectordata should be valid before processing.
- REQUIRE(out != nullptr) - OutputWriter cannot be null

---

## OutputManager.h

### OutputManager & getInstance()

Geeft het singleton-exemplaar van OutputManager terug.

**returns:** Referentie naar de OutputManager instantie.

---

### void setDestination(OutputDestination destination, const std::string &filename="")

Stelt de output bestemming in.

**parameters:**
- destination: Waar output naartoe moet gaan (CONSOLE, FILE, BOTH).
- filename: Optionele bestandsnaam (nodig bij FILE of BOTH).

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

### void writeStatus(const std::vector< Meeting > &meetings, const std::vector< Room > &rooms, const std::vector< CO2Record > &co2Records)=0

**precondities:**
- REQUIRE(output != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null

---

### void writeCO2(const std::vector< CO2Record > &co2Records)=0

**precondities:**
- REQUIRE(output != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null

---

### void writeCatering(const std::vector< CateringRecord > &cateringRecords)=0

**precondities:**
- REQUIRE(output != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null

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

**precondities:**
- REQUIRE(isValid()) - Meetingidentifier data should be valid.
- REQUIRE(isValid()) - Username data should be valid.
- REQUIRE(isValid()) - Participation data should be valid.
- REQUIRE(isValid()) - External data should be valid.
- REQUIRE(p.isValid()) - Participation must be valid
- REQUIRE(m.getTotalParticipants() + 1 <= room->getCapacity()) - Room capacity exceeded

**postcondities:**
- ENSURE(isValid()) - All data for participation object should be valid.

---

### Participation(const string &meetingId, const string &userName, ParticipationType type)

Constructor voor Participation .

**parameters:**
- meetingId: De identifier van de meeting waaraan deelgenomen wordt.
- userName: De naam van de deelnemer.
- type: Het type deelnemer (Internal of External).

**precondities:**
- REQUIRE(isValid()) - Meetingidentifier data should be valid.
- REQUIRE(isValid()) - Username data should be valid.
- REQUIRE(isValid()) - Participation data should be valid.
- REQUIRE(isValid()) - External data should be valid.
- REQUIRE(p.isValid()) - Participation must be valid
- REQUIRE(m.getTotalParticipants() + 1 <= room->getCapacity()) - Room capacity exceeded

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

---

## Renovation.h

### Renovation(const string &roomId, chrono::year_month_day start, chrono::year_month_day end)

Constructor voor Renovation .

**parameters:**
- roomId: identifier van de kamer.
- start: startdatum van de renovatie.
- end: eindddatum van de renovatie

**precondities:**
- REQUIRE(isValid()) - Renovation must be valid to get room ID.
- REQUIRE(isValid()) - Renovation must be valid to get start date.
- REQUIRE(isValid()) - Renovation must be valid to get end date.
- REQUIRE(isValid()) - Room must be valid before adding a renovation.
- REQUIRE(r.getRoomId() == identifier) - Renovation must belong to this room.
- REQUIRE(isValid()) - Room must be valid to check renovation status.
- REQUIRE(room != nullptr) - Room must exist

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

**precondities:**
- REQUIRE(isValid()) - Renovation must be valid to get room ID.
- REQUIRE(isValid()) - Room element should be valid to get a Room Name.
- REQUIRE(isValid()) - Room element should be valid to get a Room Identifier.
- REQUIRE(isValid()) - Room element should be valid to get a Room Capacity.
- REQUIRE(isValid()) - Room element needs to be valid to get the Campus.
- REQUIRE(isValid()) - Room element needs to be valid to get the Building.
- REQUIRE(isValid()) - Room must be valid before adding a renovation.
- REQUIRE(r.getRoomId() == identifier) - Renovation must belong to this room.
- REQUIRE(isValid()) - Room must be valid to check renovation status.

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
- REQUIRE(room != nullptr) - Room must exist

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

### bool isOccupied(const unordered_set< string > &occupiedRooms) const

Controleert of de Room bezet is op basis van een set van bezette ruimtes.

**parameters:**
- occupiedRooms: Set van identifiers van bezette ruimtes.

**returns:** true als deze Room bezet is, false anders.

---

### void markOccupied(unordered_set< string > &occupiedRooms) const

Markeert deze Room als bezet in de gegeven set.

**parameters:**
- occupiedRooms: Set van identifiers van bezette ruimtes.

---

### bool isValid() const

Controleert of de Room geldig is.

**returns:** true als de Room valid is, false anders.

---

## SystemData.h

### bool isValid() const

Controleert de interne consistentie van het systeem.

**returns:** true als alle data (rooms, meetings, participants) geldig zijn.

---

### void addCampus(const Campus &c)

Voegt een campus toe aan het systeem.

**parameters:**
- c: Campus die toegevoegd wordt.

---

### Campus * findCampusById(const std::string &id) const

Zoekt een campus op basis van ID.

**parameters:**
- id: Campus identifier.

**returns:** Pointer naar Campus of nullptr indien niet gevonden.

---

### Campus * findCampusByName(const std::string &name) const

Zoekt een campus op basis van naam.

**parameters:**
- name: Campus naam.

**returns:** Pointer naar Campus of nullptr.

---

### void addBuilding(const Building &b)

Voegt een building toe aan het systeem.

**parameters:**
- b: Building object.

---

### Building * findBuildingById(const std::string &id) const

Zoekt building op basis van ID.

**parameters:**
- id: Building identifier.

**returns:** Pointer naar Building of nullptr.

---

### void addRoom(const Room &r)

Voegt een room toe.

**parameters:**
- r: Room object.

---

### Room * findRoomById(const std::string &id) const

Zoekt room op basis van ID.

**parameters:**
- id: Room identifier.

**returns:** Pointer naar Room of nullptr.

---

### void addMeeting(const Meeting &m)

Voegt een meeting toe aan het systeem.

**parameters:**
- m: Meeting object.

**precondities:**
- REQUIRE(m.isValid()) - Meeting must be valid
- REQUIRE(!m.conflictsWith(existing)) - Room is al geboekt op deze datum

---

### Meeting * findMeetingById(const std::string &id) const

Zoekt meeting op basis van ID.

**parameters:**
- id: Meeting identifier.

**returns:** Pointer naar Meeting of nullptr.

---

### void addParticipation(const Participation &p, Meeting &m)

Voegt een participatie toe aan een meeting.

**parameters:**
- p: Participation object.
- m: Meeting waarin de participatie wordt toegevoegd.

**precondities:**
- REQUIRE(p.isValid()) - Participation must be valid
- REQUIRE(m.getTotalParticipants() + 1 <= room->getCapacity()) - Room capacity exceeded

---

### void addCatering(const Catering &c, Campus *campus)

Voegt catering toe aan een campus.

**parameters:**
- c: Catering object.
- campus: Pointer naar bestaande campus.

**precondities:**
- REQUIRE(campus != nullptr) - Campus cannot be null

---

### Catering * findCateringByCampus(const Campus &c) const

Zoekt catering op basis van campus.

**parameters:**
- c: Campus object.

---

### Catering * findCateringByRoom(const std::string &roomId) const

Zoekt catering op basis van room ID.

**parameters:**
- roomId: string room-identifier.

---

### void addRenovation(const Renovation &r)

Voegt renovatie toe aan een room.

**parameters:**
- r: Renovation object.

**precondities:**
- REQUIRE(isValid()) - Room must be valid before adding a renovation.
- REQUIRE(r.getRoomId() == identifier) - Renovation must belong to this room.
- REQUIRE(room != nullptr) - Room must exist

---

### void processMeetings(OutputWriter *out)

Verwerkt alle meetings (planning + CO2 berekening).

**parameters:**
- out: OutputWriter voor proceslogging.

**precondities:**
- REQUIRE(isValid()) - Vectordata should be valid before processing.
- REQUIRE(out != nullptr) - OutputWriter cannot be null

---

### void addCO2Record(const CO2Record &rec)

Voegt CO2 record toe.

**parameters:**
- rec: CO2Record dat opgeslagen wordt.

---

### const std::vector< CO2Record > & getCO2Records() const

**returns:** Alle CO2 records.

---

### const std::vector< CateringRecord > & getCateringRecords() const

**returns:** Alle Catering records.

---

### int getTotalCO2Emissions() const

**returns:** Totale CO2 uitstoot van alle meetings.

---

### void addOccupancyRecord(const OccupancyRecord &rec)

Voegt occupancy record toe.

**parameters:**
- rec: Occupancyrecord dat toegevoegd wordt.

---

### const std::vector< OccupancyRecord > & getOccupancyRecords() const

**returns:** Alle occupancy records.

---

### double getOccupancyRate(Meeting m) const

**parameters:**
- m: een meeting object vanwelke de ratio berekent word.

**returns:** Alle occupancy rate van 1 meeting.

---

### void addCateringRecord(const CateringRecord &rec)

Voegt catering record toe.

**parameters:**
- rec: Cateringrecord dat toegevoegd wordt.

---

### bool writeStatusReport(OutputWriter *output)

Schrijft statusrapport via de meegegeven writer.

**parameters:**
- output: Niet-null pointer naar de gewenste OutputWriter .

**returns:** true indien output niet null is.

**precondities:**
- REQUIRE(output != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null

---

### bool writeCateringFile(OutputWriter *output)

Schrijft cateringdata via de meegegeven writer.

**parameters:**
- output: Niet-null pointer naar de gewenste OutputWriter .

**returns:** true indien output niet null is.

**precondities:**
- REQUIRE(output != nullptr) - OutputWriter cannot be null

---

### bool writeCO2File(OutputWriter *output)

Schrijft CO2-data via de meegegeven writer.

**parameters:**
- output: Niet-null pointer naar de gewenste OutputWriter .

**returns:** true indien output niet null is.

**precondities:**
- REQUIRE(output != nullptr) - OutputWriter cannot be null

---

## tinyxml.h

### TiXmlAttribute()

Construct an empty attribute.

---

### TiXmlAttribute(const char *_name, const char *_value)

Construct an attribute with a name and value.

---

### const char * Name() const

Return the name of this attribute.

**precondities:**
- REQUIRE(isValid()) - Username data should be valid.
- REQUIRE(isValid()) - Room element should be valid to get a Room Name.

---

### const char * Value() const

Return the value of this attribute.

---

### int IntValue() const

Return the value of this attribute, converted to an integer.

---

### double DoubleValue() const

Return the value of this attribute, converted to a double.

---

### const TIXML_STRING & NameTStr() const

---

### int QueryIntValue(int *_value) const

---

### int QueryDoubleValue(double *_value) const

QueryDoubleValue examines the value string. See QueryIntValue() .

---

### void SetName(const char *_name)

Set the name of this attribute.

---

### void SetValue(const char *_value)

Set the value.

---

### void SetIntValue(int _value)

Set the value from an integer.

---

### void SetDoubleValue(double _value)

Set the value from a double.

---

### const TiXmlAttribute * Next() const

Get the next sibling attribute in the DOM. Returns null at end.

---

### TiXmlAttribute * Next()

---

### const TiXmlAttribute * Previous() const

Get the previous sibling attribute in the DOM. Returns null at beginning.

---

### TiXmlAttribute * Previous()

---

### bool operator==(const TiXmlAttribute &rhs) const

---

### bool operator<(const TiXmlAttribute &rhs) const

---

### bool operator>(const TiXmlAttribute &rhs) const

---

### const char * Parse(const char *p, TiXmlParsingData *data, TiXmlEncoding encoding)

---

### void Print(FILE *cfile, int depth) const

---

### void Print(FILE *cfile, int depth, TIXML_STRING *str) const

---

### void SetDocument(TiXmlDocument *doc)

---

## TiXmlAttributeSet.h

### TiXmlAttributeSet()

---

### ~TiXmlAttributeSet()

---

### void Add(TiXmlAttribute *attribute)

---

### void Remove(TiXmlAttribute *attribute)

---

### const TiXmlAttribute * First() const

---

### TiXmlAttribute * First()

---

### const TiXmlAttribute * Last() const

---

### TiXmlAttribute * Last()

---

### TiXmlAttribute * Find(const char *_name) const

---

### TiXmlAttribute * FindOrCreate(const char *_name)

---

## tinyxml.h

### TiXmlBase()

---

### ~TiXmlBase()

---

### void Print(FILE *cfile, int depth) const =0

---

### int Row() const

**zie ook:** TiXmlDocument::SetTabSize()

---

### int Column() const

See Row() .

---

### void SetUserData(void *user)

Set a pointer to arbitrary user data.

---

### void * GetUserData()

Get a pointer to arbitrary user data.

---

### const void * GetUserData() const

Get a pointer to arbitrary user data.

---

### const char * Parse(const char *p, TiXmlParsingData *data, TiXmlEncoding encoding)=0

---

### void SetCondenseWhiteSpace(bool condense)

---

### bool IsWhiteSpaceCondensed()

Return the current white space setting.

---

### void EncodeString(const TIXML_STRING &str, TIXML_STRING *out)

---

## tinyxml.h

### TiXmlComment()

Constructs an empty comment.

---

### TiXmlComment(const char *_value)

Construct a comment from text.

---

### TiXmlComment(const TiXmlComment &)

---

### TiXmlComment & operator=(const TiXmlComment &base)

---

### ~TiXmlComment()

---

### TiXmlNode * Clone() const

Returns a copy of this Comment.

---

### void Print(FILE *cfile, int depth) const

---

### const char * Parse(const char *p, TiXmlParsingData *data, TiXmlEncoding encoding)

---

### const TiXmlComment * ToComment() const

Cast to a more defined type. Will return null not of the requested type.

---

### TiXmlComment * ToComment()

Cast to a more defined type. Will return null not of the requested type.

---

### bool Accept(TiXmlVisitor *visitor) const

---

## TiXmlCursor.h

### TiXmlCursor()

---

### void Clear()

---

## tinyxml.h

### TiXmlDeclaration()

Construct an empty declaration.

---

### TiXmlDeclaration(const char *_version, const char *_encoding, const char *_standalone)

Construct.

---

### TiXmlDeclaration(const TiXmlDeclaration &copy)

---

### TiXmlDeclaration & operator=(const TiXmlDeclaration &copy)

---

### ~TiXmlDeclaration()

---

### const char * Version() const

Version. Will return an empty string if none was found.

---

### const char * Encoding() const

Encoding. Will return an empty string if none was found.

---

### const char * Standalone() const

Is this a standalone document?

---

### TiXmlNode * Clone() const

Creates a copy of this Declaration and returns it.

---

### void Print(FILE *cfile, int depth, TIXML_STRING *str) const

---

### void Print(FILE *cfile, int depth) const

---

### const char * Parse(const char *p, TiXmlParsingData *data, TiXmlEncoding encoding)

---

### const TiXmlDeclaration * ToDeclaration() const

Cast to a more defined type. Will return null not of the requested type.

---

### TiXmlDeclaration * ToDeclaration()

Cast to a more defined type. Will return null not of the requested type.

---

### bool Accept(TiXmlVisitor *visitor) const

---

## tinyxml.h

### TiXmlDocument()

Create an empty document, that has no name.

---

### TiXmlDocument(const char *documentName)

Create a document with a name. The name of the document is also the filename of the xml.

---

### TiXmlDocument(const TiXmlDocument &copy)

---

### TiXmlDocument & operator=(const TiXmlDocument &copy)

---

### ~TiXmlDocument()

---

### bool LoadFile(TiXmlEncoding encoding=TIXML_DEFAULT_ENCODING)

---

### bool SaveFile() const

Save a file using the current document value. Returns true if successful.

---

### bool LoadFile(const char *filename, TiXmlEncoding encoding=TIXML_DEFAULT_ENCODING)

Load a file using the given filename. Returns true if successful.

---

### bool SaveFile(const char *filename) const

Save a file using the given filename. Returns true if successful.

---

### bool LoadFile(FILE *, TiXmlEncoding encoding=TIXML_DEFAULT_ENCODING)

---

### bool SaveFile(FILE *) const

Save a file using the given FILE*. Returns true if successful.

---

### const char * Parse(const char *p, TiXmlParsingData *data=0, TiXmlEncoding encoding=TIXML_DEFAULT_ENCODING)

---

### const TiXmlElement * RootElement() const

---

### TiXmlElement * RootElement()

---

### bool Error() const

---

### const char * ErrorDesc() const

Contains a textual (english) description of the error if one occurs.

---

### int ErrorId() const

---

### int ErrorRow() const

**zie ook:** SetTabSize , Row , Column

---

### int ErrorCol() const

The column where the error occured. See ErrorRow() .

---

### void SetTabSize(int _tabsize)

**zie ook:** Row , Column

---

### int TabSize() const

---

### void ClearError()

---

### void Print() const

---

### void Print(FILE *cfile, int depth=0) const

Print this Document to a FILE stream.

---

### void SetError(int err, const char *errorLocation, TiXmlParsingData *prevData, TiXmlEncoding encoding)

---

### const TiXmlDocument * ToDocument() const

Cast to a more defined type. Will return null not of the requested type.

---

### TiXmlDocument * ToDocument()

Cast to a more defined type. Will return null not of the requested type.

---

### bool Accept(TiXmlVisitor *content) const

---

## tinyxml.h

### TiXmlElement(const char *in_value)

Construct an element.

---

### TiXmlElement(const TiXmlElement &)

---

### TiXmlElement & operator=(const TiXmlElement &base)

---

### ~TiXmlElement()

---

### const char * Attribute(const char *name) const

---

### const char * Attribute(const char *name, int *i) const

---

### const char * Attribute(const char *name, double *d) const

---

### int QueryIntAttribute(const char *name, int *_value) const

---

### int QueryUnsignedAttribute(const char *name, unsigned *_value) const

QueryUnsignedAttribute examines the attribute - see QueryIntAttribute() .

---

### int QueryBoolAttribute(const char *name, bool *_value) const

---

### int QueryDoubleAttribute(const char *name, double *_value) const

QueryDoubleAttribute examines the attribute - see QueryIntAttribute() .

---

### int QueryFloatAttribute(const char *name, float *_value) const

QueryFloatAttribute examines the attribute - see QueryIntAttribute() .

---

### void SetAttribute(const char *name, const char *_value)

---

### void SetAttribute(const char *name, int value)

---

### void SetDoubleAttribute(const char *name, double value)

---

### void RemoveAttribute(const char *name)

---

### const TiXmlAttribute * FirstAttribute() const

Access the first attribute in this element.

---

### TiXmlAttribute * FirstAttribute()

---

### const TiXmlAttribute * LastAttribute() const

Access the last attribute in this element.

---

### TiXmlAttribute * LastAttribute()

---

### const char * GetText() const

---

### TiXmlNode * Clone() const

Creates a new Element and returns it - the returned element is a copy.

---

### void Print(FILE *cfile, int depth) const

---

### const char * Parse(const char *p, TiXmlParsingData *data, TiXmlEncoding encoding)

---

### const TiXmlElement * ToElement() const

Cast to a more defined type. Will return null not of the requested type.

---

### TiXmlElement * ToElement()

Cast to a more defined type. Will return null not of the requested type.

---

### bool Accept(TiXmlVisitor *visitor) const

---

## tinyxml.h

### TiXmlHandle(TiXmlNode *_node)

Create a handle from any node (at any depth of the tree.) This can be a null pointer.

---

### TiXmlHandle(const TiXmlHandle &ref)

Copy constructor.

---

### TiXmlHandle operator=(const TiXmlHandle &ref)

---

### TiXmlHandle FirstChild() const

Return a handle to the first child node.

---

### TiXmlHandle FirstChild(const char *value) const

Return a handle to the first child node with the given name.

---

### TiXmlHandle FirstChildElement() const

Return a handle to the first child element.

---

### TiXmlHandle FirstChildElement(const char *value) const

Return a handle to the first child element with the given name.

---

### TiXmlHandle Child(const char *value, int index) const

---

### TiXmlHandle Child(int index) const

---

### TiXmlHandle ChildElement(const char *value, int index) const

---

### TiXmlHandle ChildElement(int index) const

---

### TiXmlNode * ToNode() const

---

### TiXmlElement * ToElement() const

---

### TiXmlText * ToText() const

---

### TiXmlUnknown * ToUnknown() const

---

### TiXmlNode * Node() const

---

### TiXmlElement * Element() const

---

### TiXmlText * Text() const

---

### TiXmlUnknown * Unknown() const

---

## tinyxml.h

### ~TiXmlNode()

---

### const char * Value() const

---

### const TIXML_STRING & ValueTStr() const

---

### void SetValue(const char *_value)

---

### void Clear()

Delete all the children of this node. Does not affect 'this'.

---

### TiXmlNode * Parent()

One step up the DOM.

---

### const TiXmlNode * Parent() const

---

### const TiXmlNode * FirstChild() const

The first child of this node. Will be null if there are no children.

---

### TiXmlNode * FirstChild()

---

### const TiXmlNode * FirstChild(const char *value) const

---

### TiXmlNode * FirstChild(const char *_value)

The first child of this node with the matching 'value'. Will be null if none found.

---

### const TiXmlNode * LastChild() const

---

### TiXmlNode * LastChild()

The last child of this node. Will be null if there are no children.

---

### const TiXmlNode * LastChild(const char *value) const

---

### TiXmlNode * LastChild(const char *_value)

The last child of this node matching 'value'. Will be null if there are no children.

---

### const TiXmlNode * IterateChildren(const TiXmlNode *previous) const

---

### TiXmlNode * IterateChildren(const TiXmlNode *previous)

---

### const TiXmlNode * IterateChildren(const char *value, const TiXmlNode *previous) const

This flavor of IterateChildren searches for children with a particular 'value'.

---

### TiXmlNode * IterateChildren(const char *_value, const TiXmlNode *previous)

---

### TiXmlNode * InsertEndChild(const TiXmlNode &addThis)

---

### TiXmlNode * LinkEndChild(TiXmlNode *addThis)

**zie ook:** InsertEndChild

---

### TiXmlNode * InsertBeforeChild(TiXmlNode *beforeThis, const TiXmlNode &addThis)

---

### TiXmlNode * InsertAfterChild(TiXmlNode *afterThis, const TiXmlNode &addThis)

---

### TiXmlNode * ReplaceChild(TiXmlNode *replaceThis, const TiXmlNode &withThis)

---

### bool RemoveChild(TiXmlNode *removeThis)

Delete a child of this node.

---

### const TiXmlNode * PreviousSibling() const

Navigate to a sibling node.

---

### TiXmlNode * PreviousSibling()

---

### const TiXmlNode * PreviousSibling(const char *) const

Navigate to a sibling node.

---

### TiXmlNode * PreviousSibling(const char *_prev)

---

### const TiXmlNode * NextSibling() const

Navigate to a sibling node.

---

### TiXmlNode * NextSibling()

---

### const TiXmlNode * NextSibling(const char *) const

Navigate to a sibling node with the given 'value'.

---

### TiXmlNode * NextSibling(const char *_next)

---

### const TiXmlElement * NextSiblingElement() const

---

### TiXmlElement * NextSiblingElement()

---

### const TiXmlElement * NextSiblingElement(const char *) const

---

### TiXmlElement * NextSiblingElement(const char *_next)

---

### const TiXmlElement * FirstChildElement() const

Convenience function to get through elements.

---

### TiXmlElement * FirstChildElement()

---

### const TiXmlElement * FirstChildElement(const char *_value) const

Convenience function to get through elements.

---

### TiXmlElement * FirstChildElement(const char *_value)

---

### int Type() const

**precondities:**
- REQUIRE(isValid()) - Participation data should be valid.

---

### const TiXmlDocument * GetDocument() const

---

### TiXmlDocument * GetDocument()

---

### bool NoChildren() const

Returns true if this node has no children.

---

### const TiXmlDocument * ToDocument() const

Cast to a more defined type. Will return null if not of the requested type.

---

### const TiXmlElement * ToElement() const

Cast to a more defined type. Will return null if not of the requested type.

---

### const TiXmlComment * ToComment() const

Cast to a more defined type. Will return null if not of the requested type.

---

### const TiXmlUnknown * ToUnknown() const

Cast to a more defined type. Will return null if not of the requested type.

---

### const TiXmlText * ToText() const

Cast to a more defined type. Will return null if not of the requested type.

---

### const TiXmlDeclaration * ToDeclaration() const

Cast to a more defined type. Will return null if not of the requested type.

---

### TiXmlDocument * ToDocument()

Cast to a more defined type. Will return null if not of the requested type.

---

### TiXmlElement * ToElement()

Cast to a more defined type. Will return null if not of the requested type.

---

### TiXmlComment * ToComment()

Cast to a more defined type. Will return null if not of the requested type.

---

### TiXmlUnknown * ToUnknown()

Cast to a more defined type. Will return null if not of the requested type.

---

### TiXmlText * ToText()

Cast to a more defined type. Will return null if not of the requested type.

---

### TiXmlDeclaration * ToDeclaration()

Cast to a more defined type. Will return null if not of the requested type.

---

### TiXmlNode * Clone() const =0

---

### bool Accept(TiXmlVisitor *visitor) const =0

---

## TiXmlOutStream.h

### TiXmlOutStream & operator<<(const TiXmlString &in)

---

### TiXmlOutStream & operator<<(const char *in)

---

## TiXmlParsingData.h

### void Stamp(const char *now, TiXmlEncoding encoding)

---

### const TiXmlCursor & Cursor() const

---

## tinyxml.h

### TiXmlPrinter()

---

### bool VisitEnter(const TiXmlDocument &doc)

Visit a document.

---

### bool VisitExit(const TiXmlDocument &doc)

Visit a document.

---

### bool VisitEnter(const TiXmlElement &element, const TiXmlAttribute *firstAttribute)

Visit an element.

---

### bool VisitExit(const TiXmlElement &element)

Visit an element.

---

### bool Visit(const TiXmlDeclaration &declaration)

Visit a declaration.

---

### bool Visit(const TiXmlText &text)

Visit a text node.

---

### bool Visit(const TiXmlComment &comment)

Visit a comment node.

---

### bool Visit(const TiXmlUnknown &unknown)

Visit an unknown node.

---

### void SetIndent(const char *_indent)

---

### const char * Indent()

Query the indention string.

---

### void SetLineBreak(const char *_lineBreak)

---

### const char * LineBreak()

Query the current line breaking string.

---

### void SetStreamPrinting()

---

### const char * CStr()

Return the result.

---

### size_t Size()

Return the length of the result string.

---

## TiXmlString.h

### TiXmlString()

---

### TiXmlString(const TiXmlString &copy)

---

### TIXML_EXPLICIT TiXmlString(const char *copy)

---

### TIXML_EXPLICIT TiXmlString(const char *str, size_type len)

---

### ~TiXmlString()

---

### TiXmlString & operator=(const char *copy)

---

### TiXmlString & operator=(const TiXmlString &copy)

---

### TiXmlString & operator+=(const char *suffix)

---

### TiXmlString & operator+=(char single)

---

### TiXmlString & operator+=(const TiXmlString &suffix)

---

### const char * c_str() const

---

### const char * data() const

---

### size_type length() const

---

### size_type size() const

---

### bool empty() const

---

### size_type capacity() const

---

### const char & at(size_type index) const

**precondities:**
- REQUIRE(type != MeetingType::Online) - Online meetings cannot have catering
- REQUIRE(isValid()) - Meetingidentifier data should be valid.
- REQUIRE(isValid()) - Username data should be valid.
- REQUIRE(isValid()) - Participation data should be valid.
- REQUIRE(isValid()) - External data should be valid.
- REQUIRE(isValid()) - Renovation must be valid to get room ID.
- REQUIRE(isValid()) - Renovation must be valid to get start date.
- REQUIRE(isValid()) - Renovation must be valid to get end date.
- REQUIRE(isValid()) - Room must be valid before adding a renovation.
- REQUIRE(r.getRoomId() == identifier) - Renovation must belong to this room.
- REQUIRE(isValid()) - Room must be valid to check renovation status.
- REQUIRE(m.isValid()) - Meeting must be valid
- REQUIRE(!m.conflictsWith(existing)) - Room is al geboekt op deze datum
- REQUIRE(p.isValid()) - Participation must be valid
- REQUIRE(m.getTotalParticipants() + 1 <= room->getCapacity()) - Room capacity exceeded
- REQUIRE(campus != nullptr) - Campus cannot be null
- REQUIRE(room != nullptr) - Room must exist
- REQUIRE(isValid()) - Vectordata should be valid before processing.
- REQUIRE(out != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null

**postcondities:**
- ENSURE(isValid()) - Meeting must remain valid
- ENSURE(isValid()) - All data for participation object should be valid.
- ENSURE(isValid()) - Renovation should have valid data.

---

### char & operator[](size_type index) const

---

### size_type find(char lookup) const

---

### size_type find(char tofind, size_type offset) const

---

### void clear()

---

### void reserve(size_type cap)

---

### TiXmlString & assign(const char *str, size_type len)

---

### TiXmlString & append(const char *str, size_type len)

---

### void swap(TiXmlString &other)

---

## tinyxml.h

### TiXmlText(const char *initValue)

---

### ~TiXmlText()

---

### TiXmlText(const TiXmlText &copy)

---

### TiXmlText & operator=(const TiXmlText &base)

---

### void Print(FILE *cfile, int depth) const

---

### bool CDATA() const

Queries whether this represents text using a CDATA section.

---

### void SetCDATA(bool _cdata)

Turns on or off a CDATA representation of text.

---

### const char * Parse(const char *p, TiXmlParsingData *data, TiXmlEncoding encoding)

---

### const TiXmlText * ToText() const

Cast to a more defined type. Will return null not of the requested type.

---

### TiXmlText * ToText()

Cast to a more defined type. Will return null not of the requested type.

---

### bool Accept(TiXmlVisitor *content) const

---

## tinyxml.h

### TiXmlUnknown()

---

### ~TiXmlUnknown()

---

### TiXmlUnknown(const TiXmlUnknown &copy)

---

### TiXmlUnknown & operator=(const TiXmlUnknown &copy)

---

### TiXmlNode * Clone() const

Creates a copy of this Unknown and returns it.

---

### void Print(FILE *cfile, int depth) const

---

### const char * Parse(const char *p, TiXmlParsingData *data, TiXmlEncoding encoding)

---

### const TiXmlUnknown * ToUnknown() const

Cast to a more defined type. Will return null not of the requested type.

---

### TiXmlUnknown * ToUnknown()

Cast to a more defined type. Will return null not of the requested type.

---

### bool Accept(TiXmlVisitor *content) const

---

## tinyxml.h

### ~TiXmlVisitor()

---

### bool VisitEnter(const TiXmlDocument &)

Visit a document.

---

### bool VisitExit(const TiXmlDocument &)

Visit a document.

---

### bool VisitEnter(const TiXmlElement &, const TiXmlAttribute *)

Visit an element.

---

### bool VisitExit(const TiXmlElement &)

Visit an element.

---

### bool Visit(const TiXmlDeclaration &)

Visit a declaration.

---

### bool Visit(const TiXmlText &)

Visit a text node.

---

### bool Visit(const TiXmlComment &)

Visit a comment node.

---

### bool Visit(const TiXmlUnknown &)

Visit an unknown node.

---

## TxtOutputWriter.h

### TxtOutputWriter(const std::string &filename)

---

### void writeStatus(const std::vector< Meeting > &meetings, const std::vector< Room > &rooms, const std::vector< CO2Record > &co2Records) override

**precondities:**
- REQUIRE(output != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null

---

### void writeCO2(const std::vector< CO2Record > &co2Records) override

**precondities:**
- REQUIRE(output != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null

---

### void writeCatering(const std::vector< CateringRecord > &cateringRecords) override

**precondities:**
- REQUIRE(output != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null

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

### bool writeStatusReport(const std::vector< Meeting > &meetings, const std::vector< Room > &rooms, const std::vector< CO2Record > &co2Records, OutputWriter *output) const

Schrijft een statusrapport via de meegegeven writer.

**parameters:**
- meetings: Alle meetings.
- rooms: Alle rooms.
- co2Records: Alle CO2-records.
- output: Niet-null pointer naar de gewenste OutputWriter .

**returns:** true als output niet null is.

**precondities:**
- REQUIRE(output != nullptr) - OutputWriter cannot be null
- REQUIRE(output != nullptr) - OutputWriter cannot be null

---

### bool writeCO2Report(const std::vector< CO2Record > &co2Records, OutputWriter *output) const

Schrijft een CO2-rapport via de meegegeven writer.

**parameters:**
- co2Records: Alle CO2-records.
- output: Niet-null pointer naar de gewenste OutputWriter .

**returns:** true als output niet null is.

**precondities:**
- REQUIRE(output != nullptr) - OutputWriter cannot be null

---

### bool writeCateringReport(const std::vector< CateringRecord > &cateringRecords, OutputWriter *output) const

Schrijft een cateringrapport via de meegegeven writer.

**parameters:**
- cateringRecords: Alle catering-records.
- output: Niet-null pointer naar de gewenste OutputWriter .

**returns:** true als output niet null is.

**precondities:**
- REQUIRE(output != nullptr) - OutputWriter cannot be null

---

## XMLReader.h

### bool parseFile(const string &filename, SystemData &system)

Deze functie parsed een XML-bestand en vult het systeem met de ingelezen data.

**parameters:**
- filename: De naam van het te parsen XML-bestand.
- system: De SystemData instantie die gevuld wordt met de ingelezen data.

**returns:** true als het bestand succesvol geparsed werd, false bij een fout.

**zie ook:** SystemData

---

