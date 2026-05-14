# Contracts Lists

Laatste versie: 13/05/2026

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
- CO2: hoeveelheid CO2 uitstoot.

**precondities:**
- REQUIRE(type != MeetingType::Online) - Online meetings cannot have catering
- REQUIRE(campus != nullptr) - Campus cannot be null
- REQUIRE(!filename.empty()) - Filename cannot be empty
- REQUIRE(isValid(filename)) - Filename cannot be empty

**postcondities:**
- De aangemaakte Catering moet valid zijn. ENSURE( isValid() , "Catering should have valid data.");
- ENSURE(isValid()) - Meeting must remain valid
- ENSURE(true) - Catering file written successfully

---

### Catering(const std::string &campusId, float co2)

Constructor voor Catering .

**parameters:**
- campusId: identifier van de Campus .
- CO2: hoeveelheid CO2 uitstoot.

**precondities:**
- REQUIRE(type != MeetingType::Online) - Online meetings cannot have catering
- REQUIRE(campus != nullptr) - Campus cannot be null
- REQUIRE(!filename.empty()) - Filename cannot be empty
- REQUIRE(isValid(filename)) - Filename cannot be empty

**postcondities:**
- De aangemaakte Catering moet valid zijn. ENSURE( isValid() , "Catering should have valid data.");
- ENSURE(isValid()) - Meeting must remain valid
- ENSURE(true) - Catering file written successfully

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

## HelperFunctie.h

### bool isWhitespaceOnly(const std::string &s)

Controleert of een string enkel uit witruimtes bestaat.

---

### std::chrono::year_month_day createInvalidDate()

Maakt een opzettelijk ongeldige datum (29/02/2025).

---

### std::chrono::year_month_day createValidDate()

Maakt een geldige vaste datum (20/05/2025).

---

### std::chrono::year_month_day createDate(int y, unsigned m, unsigned d)

Maakt een datum op basis van jaar, maand en dag.

---

### std::string trim(const std::string &s)

Trimt whitespace rond string.

---

### std::string ymd_to_dmy(std::chrono::year_month_day date)

Zet year_month_day om naar dd/mm/yyyy.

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
- REQUIRE(false) - Room is al geboekt op deze datum
- REQUIRE(isValid()) - Vectordata should be valid before processing.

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

---

### bool getIsOnline() const

Controleert of de meeting online is.

**returns:** true indien online.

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

### ProcessResult process(SystemData *systemData, unordered_set< std::string > &occupied)

Verwerkt de meeting in het systeem.

**parameters:**
- systemData: Pointer naar het systeem.
- occupied: Set van reeds bezette ruimtes.

**returns:** ProcessResult met info of meeting verwijderd moet worden.

**precondities:**
- REQUIRE(isValid()) - Vectordata should be valid before processing.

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

## Participation.h

### Participation()

Default constructor voor Participation .

**precondities:**
- REQUIRE(isValid()) - Meetingidentifier data should be valid.
- REQUIRE(isValid()) - Username data should be valid.
- REQUIRE(isValid()) - External data should be valid.
- REQUIRE(p.isValid()) - Participation must be valid
- REQUIRE(m.getTotalParticipants() + 1 <= room->getCapacity()) - Room capacity exceeded

**postcondities:**
- ENSURE(isValid()) - All data for participation object should be valid.

---

### Participation(const string &meetingId, const string &userName, bool isExternal)

Constructor voor Participation .

**parameters:**
- meetingId: De identifier van de meeting waaraan deelgenomen wordt.
- userName: De naam van de deelnemer.

**precondities:**
- REQUIRE(isValid()) - Meetingidentifier data should be valid.
- REQUIRE(isValid()) - Username data should be valid.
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

### bool getIsExternal() const

Deze functie geeft terug of een participant extern is.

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
- REQUIRE(false) - Room is al geboekt op deze datum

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

---

### Catering * findCateringByRoom(const std::string &roomId) const

Zoekt catering op basis van room ID.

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

### void processMeetings()

Verwerkt alle meetings (planning + CO2 berekening).

**precondities:**
- REQUIRE(isValid()) - Vectordata should be valid before processing.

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

---

### const std::vector< OccupancyRecord > & getOccupancyRecords() const

**returns:** Alle occupancy records.

---

### double getOccupancyRate(Meeting m) const

**parameters:**
- Meeting: m , een meeting

**returns:** Alle occupancy rate van 1 meeting.

---

### void addCateringRecord(const CateringRecord &rec)

Voegt catering record toe.

---

### bool writeStatusReport(const std::string &filename)

Schrijft statusrapport naar bestand.

**parameters:**
- filename: Outputbestand.

**returns:** true indien succesvol geschreven.

**precondities:**
- REQUIRE(!filename.empty()) - Filename cannot be empty
- REQUIRE(isValid(filename)) - Filename cannot be empty

**postcondities:**
- ENSURE(true) - Status report written successfully

---

### bool writeCateringFile(const std::string &filename)

Schrijft cateringdata naar bestand.

**parameters:**
- filename: Outputbestand.

**returns:** true indien succesvol geschreven.

**precondities:**
- REQUIRE(!filename.empty()) - Filename cannot be empty

---

### bool writeCO2File(const string &filename)

Schrijft CO2 data naar bestand.

**parameters:**
- filename: Outputbestand.

**returns:** true indien succesvol geschreven.

**precondities:**
- REQUIRE(!filename.empty()) - Filename cannot be empty

---

## WriteReport.h

### bool isValid(const std::string &filename) const

Controleert de interne consistentie van het outputsysteem.

**returns:** true als alle data geldig zijn.

---

### bool writeStatusReport(const std::string &filename, const std::vector< Meeting > &meetings, const std::vector< Room > &rooms, const std::vector< CO2Record > &co2Records) const

**parameters:**
- filename: Doelbestand
- meetings: Alle meetings
- rooms: Alle rooms
- co2Records: Alle CO2-records

**returns:** true als succesvol, false als fout

**precondities:**
- REQUIRE(!filename.empty()) - Filename cannot be empty
- REQUIRE(isValid(filename)) - Filename cannot be empty

**postcondities:**
- ENSURE(true) - Status report written successfully

---

### bool writeCO2Report(const std::string &filename, const std::vector< CO2Record > &co2Records) const

**parameters:**
- filename: Doelbestand
- co2Records: Alle CO2-records

**returns:** true als succesvol, false als fout

**precondities:**
- REQUIRE(isValid(filename)) - Filename cannot be empty

**postcondities:**
- ENSURE(true) - CO2 file written successfully

---

### bool writeCateringReport(const std::string &filename, const std::vector< CateringRecord > &cateringRecords) const

**parameters:**
- filename: Doelbestand
- cateringRecords: Alle catering-records

**returns:** true als succesvol, false als fout

**precondities:**
- REQUIRE(isValid(filename)) - Filename cannot be empty

**postcondities:**
- ENSURE(true) - Catering file written successfully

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

