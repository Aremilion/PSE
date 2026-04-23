# Contracts Lists

Laatste versie: 02/04/2026

---

## Meeting.h

### Meeting(const string &label, const string &id, const string &roomId, std::chrono::year_month_day date, int ParticipationCount)

Constructor voor Meeting .

**parameters:**
- label: Het label van de meeting.
- id: De identifier van de meeting.
- roomId: De identifier van de room waarin de meeting plaatsvindt.
- date: De datum van de meeting.
- ParticipationCount: Het aantal participants van de meeting.

**precondities:**
- REQUIRE(isValid()) - Label needs to be valid.
- REQUIRE(isValid()) - Identifier needs to be valid.
- REQUIRE(isValid()) - Roomidentifier needs to be valid.
- REQUIRE(isValid()) - Date needs to be valid.
- REQUIRE(isValid()) - ParticipationCount needs to be valid.
- REQUIRE(isValid()) - Meetingidentifier data should be valid.
- REQUIRE(isValid()) - SystemData should be valid before planning a meeting.
- REQUIRE(isValid()) - SystemData should be valid before processing meetings.

**postcondities:**
- De aangemaakte Meeting moet valid zijn. ENSURE( isValid() , "All meetings should have valid data.");
- ENSURE(isValid()) - All meetings should have valid data.
- ENSURE(isValid()) - SystemData must be valid after planning a meeting.
- ENSURE(isValid()) - SystemData should still be valid after processing meetings.

---

### string getLabel() const

Deze functie geeft het label van de Meeting terug.

**returns:** Het label van de Meeting als string.

**precondities:**
- Meeting is valid. REQUIRE( isValid() , "All meetings should have valid data.");
- REQUIRE(isValid()) - Label needs to be valid.

---

### string getIdentifier() const

Deze functie geeft de identifier van de Meeting terug.

**returns:** De identifier van de Meeting als string.

**precondities:**
- Meeting is valid.
- REQUIRE(isValid()) - Identifier needs to be valid.
- REQUIRE(isValid()) - Room element should be valid to get a Room Identifier.

---

### string getRoomId() const

Deze functie geeft de room identifier van de Meeting terug.

**returns:** De room identifier als string.

**precondities:**
- Meeting is valid.
- REQUIRE(isValid()) - Roomidentifier needs to be valid.

---

### std::chrono::year_month_day getDate() const

Deze functie geeft de datum van de Meeting terug.

**returns:** De datum van de Meeting als type std::chrono::year_month_day.

**precondities:**
- Meeting is valid.
- REQUIRE(isValid()) - Date needs to be valid.

---

### bool isValid() const

Deze functie controleert of de Meeting geldig is.

**returns:** true indien de Meeting valid is, anders false.

**precondities:**
- REQUIRE(room != nullptr) - Meeting should be taking place in an existing room.
- REQUIRE(resultMeeting.second) - No 2 meetings in the same room at the same time
- REQUIRE(resultParticipation.second, //.second is de bool voor of de insert lukt, lukt die niet => id zal er al in "A user cannot participate twice in the same meeting."); //ALLE PARTICIPANTS MOETEN IN DE ROOM PASSEN ENSURE(room->getCapacity() >= m.getParticipationCount()) - All participants should be able to fit into one room.

---

### int getParticipationCount() const

Deze functie geeft het aantal participanten van de Meeting terug.

**returns:** Het aantal participants als integer.

**precondities:**
- Meeting is valid.
- REQUIRE(isValid()) - ParticipationCount needs to be valid.

---

### void setParticipationCount(int participation_count)

Deze functie stelt het aantal participants van de Meeting in.

**parameters:**
- participation_count: Het nieuwe aantal participanten.

---

## Participation.h

### Participation()

Default constructor voor Participation .

**precondities:**
- REQUIRE(isValid()) - ParticipationCount needs to be valid.
- REQUIRE(isValid()) - Meetingidentifier data should be valid.
- REQUIRE(isValid()) - Username data should be valid.
- REQUIRE(isValid()) - SystemData should be valid before adding participants.

**postcondities:**
- ENSURE(isValid()) - All data for participation object should be valid.
- ENSURE(isValid()) - SystemData must be valid after adding participants.
- ENSURE(size(participations)>= 1) - Every meeting should have at least 1 participant

---

### Participation(const string &meetingId, const string &userName)

Constructor voor Participation .

**parameters:**
- meetingId: De identifier van de meeting waaraan deelgenomen wordt.
- userName: De naam van de deelnemer.

**precondities:**
- REQUIRE(isValid()) - ParticipationCount needs to be valid.
- REQUIRE(isValid()) - Meetingidentifier data should be valid.
- REQUIRE(isValid()) - Username data should be valid.
- REQUIRE(isValid()) - SystemData should be valid before adding participants.

**postcondities:**
- De Participation moet valid zijn.
- ENSURE(isValid()) - All data for participation object should be valid.
- ENSURE(isValid()) - SystemData must be valid after adding participants.
- ENSURE(size(participations)>= 1) - Every meeting should have at least 1 participant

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

### bool isValid() const

Deze functie controleert of de Participation geldig is.

**returns:** true indien de Participation valid is, anders false.

**precondities:**
- REQUIRE(room != nullptr) - Meeting should be taking place in an existing room.
- REQUIRE(resultMeeting.second) - No 2 meetings in the same room at the same time
- REQUIRE(resultParticipation.second, //.second is de bool voor of de insert lukt, lukt die niet => id zal er al in "A user cannot participate twice in the same meeting."); //ALLE PARTICIPANTS MOETEN IN DE ROOM PASSEN ENSURE(room->getCapacity() >= m.getParticipationCount()) - All participants should be able to fit into one room.

---

## Room.h

### Room(const string &name, const string &id, int capacity)

Constructor voor Room .

**parameters:**
- name: De naam van de room.
- id: De identifier van de room.
- capacity: De capaciteit van de room.

**precondities:**
- De aangemaakte Room moet valid zijn.
- REQUIRE(isValid()) - Roomidentifier needs to be valid.
- REQUIRE(isValid()) - Room element should be valid to get a Room Name.
- REQUIRE(isValid()) - Room element should be valid to get a Room Identifier.
- REQUIRE(isValid()) - Room element should be valid to get a Room Capacity.
- REQUIRE(isValid()) - SystemData should be valid before adding a room.

**postcondities:**
- ENSURE(isValid()) - All rooms should have valid data.
- ENSURE(isValid()) - SystemData must be valid after adding a room.

---

### string getName() const

Deze functie geeft de naam van de Room terug.

**returns:** De naam van de Room als string.

**precondities:**
- Room is valid.
- REQUIRE(isValid()) - Room element should be valid to get a Room Name.

---

### string getIdentifier() const

Deze functie geeft de identifier van de Room terug.

**returns:** De identifier van de Room als string.

**precondities:**
- Room is valid.
- REQUIRE(isValid()) - Identifier needs to be valid.
- REQUIRE(isValid()) - Room element should be valid to get a Room Identifier.

---

### int getCapacity() const

Deze functie geeft de capacity van de Room terug.

**returns:** De capacity van de Room als integer.

**precondities:**
- Room is valid.
- REQUIRE(isValid()) - Room element should be valid to get a Room Capacity.

---

### bool isValid() const

Deze functie controleert of de Room geldig is.

**returns:** true als de Room valid is, false indien niet.

**precondities:**
- REQUIRE(room != nullptr) - Meeting should be taking place in an existing room.
- REQUIRE(resultMeeting.second) - No 2 meetings in the same room at the same time
- REQUIRE(resultParticipation.second, //.second is de bool voor of de insert lukt, lukt die niet => id zal er al in "A user cannot participate twice in the same meeting."); //ALLE PARTICIPANTS MOETEN IN DE ROOM PASSEN ENSURE(room->getCapacity() >= m.getParticipationCount()) - All participants should be able to fit into one room.

---

## SystemData.h

### void addRoom(const Room &r)

Deze functie voegt een Room element toe aan het systeem.

**parameters:**
- r: een Room element dat als input waarde van de functie gegeven wordt. Dit is het element dat, indien alle SystemData valid is, wordt toegevoegd aan de vector rooms, bevattende alle rooms die reeds aan het systeem zijn toegevoegd.

**precondities:**
- SystemData is valid.
- REQUIRE(isValid()) - SystemData should be valid before adding a room.

**postcondities:**
- Room r is toegevoegd aan rooms. SystemData blijft valid.
- ENSURE(isValid()) - SystemData must be valid after adding a room.

**zie ook:** Room

---

### void addMeeting(const Meeting &m)

Deze functie voegt een Meeting element toe aan het systeem.

**parameters:**
- m: een Meeting element dat als input waarde van de functie gegeven wordt. Dit is het element dat, indien alle SystemData valid is, wordt toegevoegd aan de vector meetings, bevattende alle meetings die reeds aan het systeem zijn toegevoegd.

**precondities:**
- SystemData is valid.
- REQUIRE(isValid()) - SystemData should be valid before planning a meeting.

**postcondities:**
- Meeting m is toegevoegd aan meetings. SystemData blijft valid.
- ENSURE(isValid()) - SystemData must be valid after planning a meeting.

**zie ook:** Meeting

---

### void addParticipation(const Participation &p, Meeting &m)

Deze functie voegt een Participation element toe aan het systeem.

**parameters:**
- p: een Participation element dat als input waarde van de functie gegeven wordt. Dit is het element dat, indien alle SystemData valid is, wordt toegevoegd aan de vector participations, bevattende alle participations die reeds aan het systeem zijn toegevoegd.

**precondities:**
- SystemData is valid.
- REQUIRE(isValid()) - SystemData should be valid before adding participants.

**postcondities:**
- Participation p is toegevoegd aan participations. SystemData blijft valid.
- ENSURE(isValid()) - SystemData must be valid after adding participants.
- ENSURE(size(participations)>= 1) - Every meeting should have at least 1 participant

**zie ook:** Participation

---

### void processMeetings()

Deze functie verwerkt alle meetings(m) in het systeem en detecteert conflicten.

**precondities:**
- SystemData is valid.
- REQUIRE(isValid()) - SystemData should be valid before processing meetings.

**postcondities:**
- Alle meetings met een roomconflict zijn verwijderd. SystemData blijft valid.
- ENSURE(isValid()) - SystemData should still be valid after processing meetings.

**zie ook:** Meeting , Room

---

### Room * findRoomById(const string &id)

Deze functie zoekt een Room aan de hand van zijn identifier.

**parameters:**
- id: De identifier van de te zoeken Room .

**returns:** Een pointer naar de gevonden Room , of nullptr als er geen room met die id bestaat.

**zie ook:** Room

---

### Meeting * findMeetingById(const string &id)

Deze functie zoekt een Meeting op basis van zijn identifier.

**parameters:**
- id: De identifier van de te zoeken Meeting .

**returns:** Een pointer naar de gevonden Meeting , of nullptr als er geen meeting met die id bestaat.

**zie ook:** Meeting

---

### int countParticipants(const string &meetingId) const

Telt het aantal participations voor een specifieke meeting.

**parameters:**
- meetingId: De identifier van de meeting.

**returns:** Het aantal participations gelinkt aan de gegeven meeting.

**zie ook:** Participation

---

### bool isValid()

Deze functie controleert of de huidige SystemData geldig is.

**returns:** true als de SystemData valid is.

**precondities:**
- Alle meetings hebben een geldig room-id.
- Geen enkele gebruiker neemt twee keer deel aan dezelfde meeting.
- Het aantal participanten overschrijdt de capaciteit van de room niet.
- REQUIRE(room != nullptr) - Meeting should be taking place in an existing room.
- REQUIRE(resultMeeting.second) - No 2 meetings in the same room at the same time
- REQUIRE(resultParticipation.second, //.second is de bool voor of de insert lukt, lukt die niet => id zal er al in "A user cannot participate twice in the same meeting."); //ALLE PARTICIPANTS MOETEN IN DE ROOM PASSEN ENSURE(room->getCapacity() >= m.getParticipationCount()) - All participants should be able to fit into one room.

---

### bool writeStatusReport(const std::string &filename)

Deze functie chrijft een statusrapport van het systeem naar een bestand.

**parameters:**
- filename: De naam van het outputbestand.

**returns:** true als het bestand succesvol aangemaakt werd, false als het bestand niet geopend kon worden.

**zie ook:** Meeting , Room , Participation

---

### string ymd_to_dmy(std::chrono::year_month_day date)

Deze functie zet een datum van year_month_day formaat om naar een leesbare string.

**parameters:**
- date: De datum in year_month_day formaat.

**returns:** Een string met de datum in "dd/mm/yyyy" formaat.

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

