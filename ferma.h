#pragma once
#include "leguma.h"
#include "patrat.h"
#include <iostream>

class Ferma{
    private:
    int L; //Lungimea terenului (cate patrate avem)
    Patrat** teren; //Terenul in sine

public:
    Ferma(); //Constructor fara parametrii
    Ferma(int dimensiune); //Constructor cu parametrii
    ~Ferma(); //Destructor

    //Preluam datele fermei
    int getDimensiune() const;
    Patrat* getPatrat(int l, int c) const;

};