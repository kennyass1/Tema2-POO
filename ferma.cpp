#include "ferma.h"

Ferma::Ferma(){
    L = 0;
    teren = nullptr;
}

Ferma::Ferma(int dimensiune){ //Cream o ferma
    this->L = dimensiune;
    if (L <= 0) { //Teren inexistent
        teren = nullptr;
        return;
    }

    teren = new Patrat*[L];
    for(int i = 0; i < L; i++){
        teren[i] = new Patrat[L];
    }
}

Ferma::~Ferma(){
    if (teren == nullptr) {
        return; //Teren inexistent, nu eliberam nimic
    }

    //Eliberam terenul
    for(int i = 0; i < L; i++){
        delete[] teren[i];
    }
    delete[] teren;
}

int Ferma::getDimensiune() const{
    return L;
}

Patrat* Ferma::getPatrat(int l, int c) const{
    return &teren[l][c];
}