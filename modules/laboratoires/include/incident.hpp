#pragma once
#include <string>

namespace uin {
    enum class EtatIncident { Signale ,EnCours,Resolu};

    class Incident {
    public:
        Incident(int id, std::string codePoste,
                std::string matriculeSignalant, std::string description);
                
        int id() const { return id_; }
        const std::string& codePoste() const { return codePoste_; }
        const std::string& description() const { return description_; }
        EtatIncident etat() const { return etat_; }

        bool prendreEncharge();
        bool resoudre();
        bool definirEtat(EtatIncident nouvelEtat);
        
    private:
     int id_;
     std::string codePoste_;
     std::string matriculeSignalant_;
     std::string description_;
     EtatIncident etat_ = EtatIncident::Signale;    
    };
    
}