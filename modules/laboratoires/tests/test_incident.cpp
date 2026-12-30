#include "incident.hpp"
#include <iostream>

int main() {
    uin::Incident inc(1, "LAB1-P03" , "2026001", "Ecran noir");

    std::cout << std::boolalpha;
    std::cout << "Etat initial = Signale : " << (inc.etat() == uin::EtatIncident::Signale) << "\n";
    std::cout << "prendreEncharge : " << inc.prendreEncharge() <<  "\n";
    std::cout << "resoudre (1er) : " << inc.resoudre() << "\n";
    std::cout << "resoudre (2e) : " << inc.resoudre() << "\n"; 

    uin::Incident inc2(2, "LAB1-P04" , "2026002" , "Clavier HS");
    std::cout << "Cas 5 resoudre sans prise en charge : " << inc2.resoudre() << "\n";
    std::cout << "Cas 5 etat toujours signale : " << (inc2.etat() == uin::EtatIncident::Signale) << "\n";

    uin::Incident inc3(3, "LAB2-P01", "2026003", "Souris morte");
    std::cout << "Cas 6 prendreEncharge (1er) : " << inc3.prendreEncharge() << "\n";
    std::cout << "Cas 6 prendreEncharge (2e) : " << inc3.prendreEncharge() << "\n";
    
    return 0;      
}