#include "leguma.h"

Leguma::Leguma(){
    nume[0] = '\0';
    timp_cultivare = 0;
    cost = 0;
    pret_vanzare = 0;
    profit_zilnic = 0.0;
    regulaNA = false;
}

void Leguma::setNume(const char* nume_leguma){
    if (nume_leguma != nullptr) {
        strncpy(this->nume, nume_leguma,30);
        this->nume[30] = '\0';
    }
}

void Leguma::setTimpCultivare(int timp){
    this->timp_cultivare = timp;
}

void Leguma::setCost(int cost){
    this->cost = cost;
}

void Leguma::setPretVanzare(int pret_vanzare){
    this->pret_vanzare = pret_vanzare;
}

void Leguma::setProfitZilnic(double profit_zilnic){
    this->profit_zilnic = profit_zilnic;
}

void Leguma::setRegulaNA(bool regulaNA){
    this->regulaNA = regulaNA;
}

const char* Leguma::getNume() const{
    return nume;
}

int Leguma::getTimpCultivare() const{
    return timp_cultivare;
}

int Leguma::getCost() const{
    return cost;
}

int Leguma::getPretVanzare() const{
    return pret_vanzare;
}

double Leguma::getProfitZilnic() const{
    return profit_zilnic;
}

bool Leguma::getRegulaNA() const{
    return regulaNA;
}