#include "XMLReader.h"
#include <iostream>
#include "SystemData.h"


using namespace std;

int main(){

    SystemData system;
    XMLReader reader;

    if(reader.parseFile("../example.XML", system)){
        system.writeStatusReport("../statusreport.txt");
    }
    else{
        cout << "Parsing failed\n";
    }

    return 0;
}