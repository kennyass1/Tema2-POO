#include <iostream>
#include <fstream>
#include "leguma.h"
#include "patrat.h"
#include "ferma.h"
#include "simulare.h"

using namespace std;

int main(int argc,char* argv[3]){
    if(argc != 3){
        cout << "Eroare!" << endl;
        return 1;
    }

    Simulare simulare;

    //Pregatim simularea cu fisierul de intrare
    simulare.setup(argv[1]);

    //Pregatim afisarea in fisierul de iesire
    simulare.scrieSimulare(argv[2]);

    //Rulam simularea
    simulare.simulare();

    
    return 0;

}