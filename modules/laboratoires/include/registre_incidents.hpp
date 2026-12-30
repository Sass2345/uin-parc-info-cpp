#pragma once
#include "incident.hpp"
#include <string>
#include <vector>

namespace uin {

class RegistreIncidents {
public:
    int signaler(std::string codePoste, std::string matriculeSignalant,
                 std::string description);
    bool prendreEncharge(int id);
    bool resoudre(int id);
    int compter(EtatIncident etat) const;

private:
    std::vector<Incident> incidents_;
    int prochainId_ = 1;
};

} // namespace uin