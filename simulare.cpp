#include "simulare.h"

Simulare::Simulare(){
    L = 0;
    ZILE = 0;
    N = 0;
    M = 0;
    BANI = 0;
    bani_curenti = 0;
    ferma = nullptr;
    catalog_legume = nullptr;
    ordine_profitoare = nullptr;
    rotatie_legume = nullptr;
}

Simulare::~Simulare(){
    if(ferma != nullptr)
        delete ferma;
    if(catalog_legume != nullptr)
        delete[] catalog_legume;
    if(ordine_profitoare != nullptr)
        delete[] ordine_profitoare;

    if(rotatie_legume != nullptr){
        for(int i = 0; i < N; i++){
            delete[] rotatie_legume[i];
        }
        delete[] rotatie_legume;
    }

    fout.close();
}

void Simulare::citesteLegume(std::ifstream& fin) {
    for(int i = 0; i < N; i++){
        char temp_nume[31];
        int temp_timp, temp_cost, temp_pret;

        fin >> temp_nume >> temp_timp >> temp_cost >> temp_pret; //Datele legumei pe care le vom introduce in obiectul Leguma[i] cu functiile de get aferente

        catalog_legume[i].setNume(temp_nume);
        catalog_legume[i].setTimpCultivare(temp_timp);
        catalog_legume[i].setCost(temp_cost);
        catalog_legume[i].setPretVanzare(temp_pret);

        double profit = 0.0;
        if(temp_timp > 0){
            profit = (double)(temp_pret - temp_cost) / temp_timp; //Calculam profitul legumei
        }
        catalog_legume[i].setProfitZilnic(profit); 
        catalog_legume[i].setRegulaNA(false);
        ordine_profitoare[i] = i; //Le introducem intr-un catalog in functie de ordinea profitului lor
    }
}

void Simulare::citesteRotatie(std::ifstream &fin){ //Realizam matricea de "rotatie" ce retine date despre fiecare regula dintre legume
    char buff[31];
    fin >> buff >> M;

    for(int i = 0; i < M; i++){
        char nume1[31], nume2[32];
        fin >> nume1 >> nume2;

        int id1 = getIndexLeguma(nume1);
        if(id1 == -1) continue;

        if(strcmp(nume2, "N/A") == 0){
            catalog_legume[id1].setRegulaNA(true);
        }
        else{
            int id2 = getIndexLeguma(nume2);
            if(id2 != -1){
                rotatie_legume[id1][id2] = true;
            }
        }
    }
}

void Simulare::CalculeazaOrdineProfitoare(){ //Ordonam legumele dupa cat de profitabile sunt
                                             //Profitul este unul realizat per ciclu de plantare/culegere
    for(int i = 0; i < N-1; i++){
        for(int j = 0; j < N-i-1; j++){
            int idx1 = ordine_profitoare[j];
            int idx2 = ordine_profitoare[j+1];

            //Calculam cu profit total/ciclu 
            int profit1 = catalog_legume[idx1].getPretVanzare() - catalog_legume[idx1].getCost();
            int profit2 = catalog_legume[idx2].getPretVanzare() - catalog_legume[idx2].getCost();

            if(profit1 < profit2){
                int temp = ordine_profitoare[j];
                ordine_profitoare[j] = ordine_profitoare[j+1];
                ordine_profitoare[j+1] = temp;
            }

            else if(profit1 == profit2){
                //Profit egal => luam timpul mai scurt
                if(catalog_legume[idx1].getTimpCultivare() > catalog_legume[idx2].getTimpCultivare()){
                    int temp = ordine_profitoare[j];
                    ordine_profitoare[j] = ordine_profitoare[j+1];
                    ordine_profitoare[j+1] = temp;
                }
            }

        }
    }
}

void Simulare::setup(const char* fisier_intrare){ //Pregatim terenul aferent cu datele citite din fisier
    std::ifstream fin(fisier_intrare);
    if(!fin){
        std::cout << "Eroare la deschiderea fisierului de intrare!" << std::endl;
        return;
    }

    int L_duplicat;
    fin >> L >> L_duplicat >> ZILE >> BANI >> N;
    
    if(L != L_duplicat){
        std::cout << "EROARE: Dimensiunile fermei nu sunt egale!" << std::endl;
        return;
    }
    
    this->bani_curenti = BANI;

    // Alocare structuri
    ferma = new Ferma(L);
    catalog_legume = new Leguma[N];
    ordine_profitoare = new int[N];

    rotatie_legume = new bool*[N];
    for(int i = 0; i < N; i++){
        rotatie_legume[i] = new bool[N];
        for(int j = 0; j < N; j++){
            rotatie_legume[i][j] = false;
        }
    }

    // Citire date
    citesteLegume(fin);
    citesteRotatie(fin);
    CalculeazaOrdineProfitoare();

    fin.close();
}


int Simulare::getIndexLeguma(const char* nume_leguma) const{ //Preluam indexul aferent legumei
    for(int i = 0; i < N; i++){
        if(strcmp(catalog_legume[i].getNume(), nume_leguma) == 0) {
            return i;
        }
    }
    return -1;
}

void Simulare::scrieSimulare(const char* fisier_iesire){ //Deschidem fisierul de iesire ce contine rezultatele simularii noastre
    this->fout.open(fisier_iesire);
    if(!this->fout){
        std::cout << "Eroare la deschiderea fisierului de iesire!" << std::endl;
        return;
    }
}

void Simulare::ScrieFormatat(int l, int c){ //Realizeaza scrierea in format 00x00
    if(l < 10){
        fout << '0';
    }
    fout << l << 'x';
    if(c < 10){
        fout << '0';
    }
    fout << c;
}

void Simulare::logCulegere(int zi, int l, int c){ //Afisam fiecare culegere facuta
    fout << zi << " culege ";
    ScrieFormatat(l, c);
    fout << std::endl;
}

void Simulare::CulegeTotCeSePoate(int zi){ //Culegem tot ce se poate din ferma
    for(int l = 0; l < L; l++){
        for(int c = 0; c < L; c++){
            Patrat* p = ferma->getPatrat(l, c); //Ne uitam intr-un patrat

            if(!p->esteLiber() && zi >= p->getZiCulegere()){ //Daca se poate culege
                bani_curenti += p->getLegumaPlantata()->getPretVanzare(); //Adaugam ce am vandut
                logCulegere(zi, l, c); //Adaugam culegerea in log
                p->culege(zi); //Culegem
            }
        }
    }
}

void Simulare::logPlantare(int zi, int l, int c, Leguma* leguma){ //Retinem fiecare plantare pe care am facut-o si o scriem
    fout << zi << " planteaza ";
    ScrieFormatat(l, c);
    fout << " " << leguma->getNume() << std::endl;
}

int Simulare::gasesteLegumaDePlantat(Patrat* p, int zi) const{ //Vedem ce putem planta
    for(int i = 0; i < N; i++){
        int id_leguma_testata = ordine_profitoare[i]; //Ne uitam in "catalogul profitor"
        if(verificaRotatie(p, zi, id_leguma_testata)){ //Vedem rotatia
            return id_leguma_testata;
        }
    }
    return -1;
}


void Simulare::PlanteazaCatSePoate(int zi){ //Plantam tot ce se poate
    for(int l = 0; l < L; l++){
        for(int c = 0; c < L; c++){
            Patrat* p = ferma->getPatrat(l, c);

            if(p->esteLiber()){ //Daca este terenul liber
                int id_leguma_optima = gasesteLegumaDePlantat(p, zi); //Vedem ce leguma e cel mai bine sa plantam

                if(id_leguma_optima != -1){ //Avem ce planta
                    Leguma* leguma_de_plantat = &catalog_legume[id_leguma_optima]; //Preluam datele legumei
                    bani_curenti -= leguma_de_plantat->getCost(); //Platim banii pentru plantare
                    p->planteaza(leguma_de_plantat, zi, id_leguma_optima); //O plantam
                    logPlantare(zi, l, c, leguma_de_plantat); //Introducem datele in log
                }
            }
        }
    }
}

bool Simulare::verificaRotatie(Patrat* p, int zi_curenta, int id_leguma) const {
    Leguma* leguma = &catalog_legume[id_leguma];

    // Regula 4
    if(bani_curenti < leguma->getCost()){
        return false;
    }

    // Regula 5 
    if(zi_curenta + leguma->getTimpCultivare() > ZILE){
        return false;
    }

    int id_ultima_culeasa = p->getIdUltimaLegumaCuleasa();
    int zi_ultima_culegere = p->getZiUltimaCulegere();

    // Cazul 1: Pamant nou
    if(id_ultima_culeasa == -1){
        // Pe pamant nou plantam doar legume cu regula N/A
        return leguma->getRegulaNA();
    }

    // Cazul 2: Pamant folosit deja
    // Trebuie sa treaca macar o zi de la culegere
    if(zi_curenta <= zi_ultima_culegere){
        return false;
    }

    // Regula 1 
    if(id_leguma == id_ultima_culeasa){
        if(zi_curenta < zi_ultima_culegere + 3){
            return false;
        }
    }

    // Daca leguma are N/A putem sa o plantam oricand dupa orice
    if(leguma->getRegulaNA()){
        return true;
    }

    // Daca nu are N/A verificam matricea de rotatie a legumelor
    return rotatie_legume[id_leguma][id_ultima_culeasa];
}



void Simulare::simulare(){ //Incepem sa simulam toate zilele
    for(int i = 1; i <= ZILE; i++){
        CulegeTotCeSePoate(i);
        PlanteazaCatSePoate(i);
    }

    fout << "SUMA_FINALA: " << bani_curenti << std::endl; //Vedem cati bani am facut
    fout.close();
}
