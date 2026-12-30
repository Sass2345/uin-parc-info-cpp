#include "registre_incidents.hpp"
#include <utility>

namespace uin {

RegistreIncidents::RegistreIncidents(ObservateurIncidents* observateurs) noexcept
    : observateurs_(observateurs) {}

int RegistreIncidents::signaler(std::string codePoste, std::string matriculeSignalant,
                                std::string description) {
    const int id = prochainId_++;
    incidents_.emplace_back(id, std::move(codePoste),
                            std::move(matriculeSignalant), std::move(description));

    if (observateurs_ != nullptr) {
        observateurs_->notifier(EvenementIncident{
            id,
            incidents_.back().codePoste(),
            "Incident signale"
        });
    }
    return id;
}

bool RegistreIncidents::prendreEncharge(int id) {
    for (Incident& inc : incidents_) {
        if (inc.id() == id) {
            const bool ok = inc.prendreEncharge();
            if (ok && observateurs_ != nullptr) {
                observateurs_->notifier(EvenementIncident{
                    id,
                    inc.codePoste(),
                    "Incident pris en charge"
                });
            }
            return ok;
        }
    }
    return false;
}

bool RegistreIncidents::resoudre(int id) {
    for (Incident& inc : incidents_) {
        if (inc.id() == id) {
            const bool ok = inc.resoudre();
            if (ok && observateurs_ != nullptr) {
                observateurs_->notifier(EvenementIncident{
                    id,
                    inc.codePoste(),
                    "Incident resolu"
                });
            }
            return ok;
        }
    }
    return false;
}

bool RegistreIncidents::reinitialiserEtat(int id, EtatIncident nouvelEtat) {
    for (Incident& inc : incidents_) {
        if (inc.id() == id) {
            return inc.definirEtat(nouvelEtat);
        }
    }
    return false;
}

int RegistreIncidents::compter(EtatIncident etat) const {
    int n = 0;
    for (const Incident& inc : incidents_) {
        if (inc.etat() == etat) {
            ++n;
        }
    }
    return n;
}

} // namespace uin