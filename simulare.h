#pragma once
#include "ferma.h"
#include "leguma.h"
#include "patrat.h"
#include <iostream>
#include <fstream>

//Simulator care va realiza intregul algoritm

class Simulare {
    private: //Datele de intrare
    int L,ZILE,N,M;
    long long BANI;

    //Stare curenta
    long long bani_curenti;

    //Componentele fermei
    Ferma* ferma;
    Leguma* catalog_legume;

    //Strategie de maximizare a profitului si rotatie
    int* ordine_profitoare; //Sortat dupa profitabilitate
    bool** rotatie_legume; //Matrice de rotatie

    std::ofstream fout; //Fisier de output

public:

    Simulare(); //Constructor fara parametrii
    ~Simulare(); //Destructor

    //Functii de inceput
    void citesteLegume(std::ifstream& fin);
    void citesteRotatie(std::ifstream& fin);
    void CalculeazaOrdineProfitoare();
    int getIndexLeguma(const char* nume_leguma) const;
    void setup(const char* fisier_intrare);

    //Functii de simulare
    void rulareazaZi(int zi);
    void CulegeTotCeSePoate(int zi);
    void PlanteazaCatSePoate(int zi);
    void simulare();

    //Functii de strategie
    int gasesteLegumaDePlantat(Patrat* patrat,int zi_curenta) const;
    bool verificaRotatie(Patrat* patrat,int zi_curenta,int id_leguma) const;

    //Functii de output
    void logPlantare(int zi,int l,int c,Leguma* leguma);
    void logCulegere(int zi,int l,int c);
    void ScrieFormatat(int l, int c); //Scrierea de tipul 00X00
    void scrieSimulare(const char* fisier_iesire);




};