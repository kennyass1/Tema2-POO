#pragma once
#include <iostream>
#include <cstring>

class Leguma {
    private:
    char nume[31]; //Numele legumei
    int timp_cultivare; //Dupa cat timp se poate cultiva
    int cost; //Cat costa sa o plantam
    int pret_vanzare; //Cu cat o vindem
    double profit_zilnic; //Un profit zilnic pe care ni-l aduce leguma
    bool regulaNA; //verificare daca are N/A la rotatie

public:
    Leguma(); //Constructor fara parametrii

    //Setam datele legumei
    void setNume(const char* nume_leguma);
    void setTimpCultivare(int timp);
    void setCost(int cost);
    void setPretVanzare(int pret_vanzare);
    void setProfitZilnic(double profit_zilnic);
    void setRegulaNA(bool regulaNA);

    //Preluam datele legumei
    const char* getNume() const;
    int getTimpCultivare() const;
    int getCost() const;
    int getPretVanzare() const;
    double getProfitZilnic() const;
    bool getRegulaNA() const;

};