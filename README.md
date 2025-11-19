[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/rgoi0BWr)

Nume: Manea Luca-Mihail
Grupa: 321AB
OS: Ubuntu 24.04
IDE: Visual Studio Code

Strategia de maximizare a sumei finale:
    ->Strategia este realizata de functiile CalculeazaOrdineProfitoare si gasesteLegumaDePlantat
    ->Strategia este una greedy in care sortam descrescator toate legumele in functie de profitul total per ciclu de plantare/culegere, iar pentru un profit egal, alegem leguma cu ciclul cel mai scurt ca timp
    ->In fiecare zi, simulatorul parcurge fiecare patrat liber si incearca sa planteze prima leguma din aceasta lista de legume sortata dupa regulile de mai sus => respecta regulile de buget, timp si rotatie