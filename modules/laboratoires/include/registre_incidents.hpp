#pragma once
#include "incident.hpp"
#include "observateur_incident.hpp"
#include <string>
#include <vector>

namespace uin {

class RegistreIncidents {
public:
    explicit RegistreIncidents(ObservateurIncidents* observateurs = nullptr) noexcept;

    int signaler(std::string codePoste, std::string matriculeSignalant,
                 std::string description);
    bool prendreEncharge(int id);
    bool resoudre(int id);
    bool reinitialiserEtat(int id, EtatIncident nouvelEtat);
    int compter(EtatIncident etat) const;

private:
    std::vector<Incident> incidents_;
    int prochainId_ = 1;
    ObservateurIncidents* observateurs_{nullptr};
};

} // namespace uin