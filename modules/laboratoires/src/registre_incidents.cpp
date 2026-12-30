#include "registre_incidents.hpp"
#include <utility>

namespace uin {

int RegistreIncidents::signaler(std::string codePoste, std::string matriculeSignalant,
                                std::string description) {
    const int id = prochainId_++;
    incidents_.emplace_back(id, std::move(codePoste),
                            std::move(matriculeSignalant), std::move(description));
    return id;
}

bool RegistreIncidents::prendreEncharge(int id) {
    for (Incident& inc : incidents_) {
        if (inc.id() == id) return inc.prendreEncharge();
    }
    return false;
}

bool RegistreIncidents::resoudre(int id) {
    for (Incident& inc : incidents_) {
        if (inc.id() == id) return inc.resoudre();
    }
    return false;
}

int RegistreIncidents::compter(EtatIncident etat) const {
    int n = 0;
    for (const Incident& inc : incidents_) {
        if (inc.etat() == etat) ++n;
    }
    return n;
}

} // namespace uin