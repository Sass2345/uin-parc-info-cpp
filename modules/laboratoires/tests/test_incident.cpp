#include "incident.hpp"
#include <iostream>

int main() {
    uin::Incident inc(1, "LAB1-P03" , "2026001", "Ecran noir");

    std::cout << std::boolalpha;
    std::cout << "Etat initial = Signale : " << (inc.etat() == uin::EtatIncident::Signale) << "\n";
    std::cout << "prendreEncharge : " << inc.prendreEncharge() <<  "\n";
    std::cout << "resoudre (1er) : " << inc.resoudre() << "\n";
    std::cout << "resoudre (2e) : " << inc.resoudre() << "\n";
    return 0;      
}