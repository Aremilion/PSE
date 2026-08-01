#ifndef XMLREADER_H
#define XMLREADER_H

#include <string>
#include "XMLparser/tinyxml.h"
#include "SystemData.h"

using namespace std;

// Design note — why this file has no REQUIRE/ENSURE contracts:
// since input is user driven, and cant be trusted on correctness al errors are skipped gracefully.
// this is so that the system doesn't crash because of incorrect input.

/**
 * @class XMLReader
 * @brief Parseert een XML-invoerbestand en vult een SystemData-object met de ingelezen data.
 *
 * Fungeert als wrapper rond TinyXML: leest campussen, gebouwen, zalen, meetings,
 * participaties, renovaties en catering in vanuit XML en zet ze om naar de
 * corresponderende domeinobjecten. Ongeldige of ontbrekende elementen worden
 * overgeslagen met een waarschuwing via de OutputManager.
 */
class XMLReader  {
public:


    /**
    * @brief Deze functie parsed een XML-bestand en vult het systeem met de ingelezen data.
    * @details Leest rooms, meetings en participations uit het XML-bestand en voegt
    * deze toe aan het systeem. Controleert ook of het systeem valid is na het inlezen.
    * @param filename De naam van het te parsen XML-bestand.
    * @param system De SystemData instantie die gevuld wordt met de ingelezen data.
    * @return true als het bestand succesvol geparsed werd, false bij een fout.
    * @pre REQUIRE(system.properlyConstructed(), "XMLReader::parseFile requires a properly constructed SystemData object")
    *      — dit is het enige precondition van dit bestand: het gaat over de caller-gecontroleerde
    *      bestemming, niet over de inhoud van het (niet-vertrouwde) XML-bestand zelf.
    * @see SystemData
    */
    static bool parseFile(const string& filename, SystemData& system);

    /**
    * @brief Deze functie parsed een datumstring naar een object met type std::chrono::year_month_day.
    * @details Verwacht een datum in het formaat "yyyy-mm-dd".
    * @param DateString De datum als string in "yyyy-mm-dd" formaat.
    * @return De datum als std::chrono::year_month_day.
    */
    static std::chrono::year_month_day parseDate(const string &DateString);

private:

    /**
    * @brief Deze functie parsed alle ROOM-elementen uit de XML en voegt die toe aan het systeem.
    * @details Ongeldige of onvolledige room-elementen worden overgeslagen met een warning.
    * @param root Het root XML-element van het te parsen bestand.
    * @param system De SystemData instantie waaraan de rooms toegevoegd worden.
    * @see Room, SystemData, Campuses, Buildings
    */
    static void parseRooms(TiXmlElement* root, SystemData& system);

    /**
    * @brief Deze functie parsed alle MEETING- en PARTICIPATION-elementen uit de XML en voegt die toe aan het systeem.
    * @details Meetings worden eerst ingelezen, daarna worden participations gekoppeld aan
    * hun bijhorende meeting. Ongeldige of onvolledige elementen worden overgeslagen met een waarschuwing.
    * @param root Het root XML-element van het te parsen bestand.
    * @param system De SystemData instantie waaraan de meetings en participations toegevoegd worden.
    * @return true als alle participaties geldig en uniek waren, false als er een duplicate
    *         participant werd geweigerd (het bestand bevatte dus ongeldige invoer).
    * @see Meeting, Participation, SystemData
    */
    static bool parseMeetingsAndParticipations(TiXmlElement* root, SystemData& system);

    /**
     * @brief deze functie parsed een xml bestand tot een campus-object
     * @details verwacht een xml-bestand met campussen in.
     * @param root, start van de XML
     * @param system , ons Systeem(systemdata
     * @return Void
     */
    static void parseCampuses(TiXmlElement* root, SystemData& system) ;

    /**
    * @brief deze functie parsed een xml bestand tot een buidling-object
    * @details verwacht een xml-bestand met Buidlings in.
    * @param root, start van de XML
     * @param system , ons Systeem(systemdata
     * @return Void
    */
    static void parseBuildings(TiXmlElement* root, SystemData& system);
    /**
   * @brief deze functie parsed een xml bestand tot een Renovations-object
   * @details verwacht een xml-bestand met Renovations in.
   * @param root, start van de XML
    * @param system , ons Systeem(systemdata
    * @return Void
   */
    static void parseRenovations(TiXmlElement* root, SystemData& system);

    /**
    * @brief deze functie parsed een xml bestand tot een Catering-object
    * @details verwacht een xml-bestand met Renovations in.
    * @param root, start van de XML
    * @param system , ons Systeem(systemdata
    * @return Void
    */
    static void parseCatering(TiXmlElement* root , SystemData& system);
};





#endif