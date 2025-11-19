#pragma once
#include "leguma.h"


class Patrat {

    private:
    Leguma* leguma_plantata; //Leguma pe care o plantam pe patratel
    int id_leguma_plantata; //Un id al ei dupa care o putem recunoaste mai usor
    int zi_plantare; //In ce zi am plantat
    int zi_culegere; //In ce zi am cules
    int id_leguma_ultima_culeasa; //Ultima leguma culeasa pe patrat(pentru regula N/A)
    int zi_ultima_culegere; //Ultima zi in care am cules

public:
    Patrat(); //Constructor fara parametrii

    bool esteLiber() const; //Verificam daca este liber patratul
    
    //Preluam datele patratului
    int getZiCulegere() const;
    Leguma* getLegumaPlantata() const;
    int getIdUltimaLegumaCuleasa() const;
    int getZiUltimaCulegere() const;

    //Functii de manipulat patratul
    void planteaza(Leguma* leguma,int zi_curenta,int id_leguma);
    void culege(int zi_curenta);


};