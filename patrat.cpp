#include "patrat.h"

//Constructor fara parametru
Patrat::Patrat(){
    leguma_plantata = nullptr;
    id_leguma_plantata = -1;
    zi_plantare = 0;
    zi_culegere = 0;
    id_leguma_ultima_culeasa = -1;
    zi_ultima_culegere = -1;
}

bool Patrat::esteLiber() const{
    return leguma_plantata == nullptr;
}

int Patrat::getZiCulegere() const{
    return zi_culegere;
}

Leguma* Patrat::getLegumaPlantata() const{
    return leguma_plantata;
}

int Patrat::getIdUltimaLegumaCuleasa() const{
    return id_leguma_ultima_culeasa;
}

int Patrat::getZiUltimaCulegere() const{
    return zi_ultima_culegere;
}

//Functia de plantat o leguma in patrat
void Patrat::planteaza(Leguma* leguma, int zi_curenta,int id_leguma){
    //Preluam datele esentiale a unei plantari
    leguma_plantata = leguma;
    zi_plantare = zi_curenta;
    id_leguma_plantata = id_leguma;

    //Calculam ziua de culegere
    zi_culegere = zi_plantare + leguma_plantata->getTimpCultivare();
}



void Patrat::culege(int zi_curenta){
    //Setam valorile dupa culegere
    id_leguma_ultima_culeasa = id_leguma_plantata;
    zi_ultima_culegere = zi_curenta;

    //Eliberam patratul
    leguma_plantata = nullptr;
    id_leguma_plantata = -1;
    zi_plantare = 0;
    zi_culegere = 0;
}