#include "incident.hpp"
#include <utility>

namespace uin 
{
 Incident::Incident(int id, std::string codePoste,
                std::string matriculeSignalant ,std::string description)
        : id_(id), codePoste_(std::move(codePoste)), 
        matriculeSignalant_(std::move(matriculeSignalant)),
        description_(std::move(description)) {}
        
        bool Incident::prendreEncharge() {
            if (etat_ != EtatIncident::Signale) return false;
            etat_ = EtatIncident::EnCours;
            return true;
        } 
    bool Incident::resoudre() {
        if (etat_ != EtatIncident::EnCours) return false;
        etat_ = EtatIncident::Resolu;
        return true;
    } 
    bool Incident::definirEtat(EtatIncident nouvelEtat) {
        etat_ = nouvelEtat;
        return true;
    }   
} // namespace uin  

