#include "XMLReader.h"
#include <iostream>

using namespace std;

int main(){

    SystemData system;
    XMLReader reader;

    if(reader.parseFile("../example.XML", system)){
        cout << "File parsed successfully\n";
    }
    else{
        cout << "Parsing failed\n";
    }

    return 0;
}