#include "commandes_incident.hpp"
#include "registre_incidents.hpp"

namespace uin {

CommandePrendreEnCharge::CommandePrendreEnCharge(RegistreIncidents& registre,
                                                 int idIncident) noexcept
    : registre_(registre), idIncident_(idIncident) {}

bool CommandePrendreEnCharge::executer() {
    return registre_.prendreEncharge(idIncident_);
}

bool CommandePrendreEnCharge::annuler() {
    return registre_.reinitialiserEtat(idIncident_, EtatIncident::Signale);
}

CommandeResoudreIncident::CommandeResoudreIncident(RegistreIncidents& registre,
                                               int idIncident) noexcept
    : registre_(registre), idIncident_(idIncident) {}

bool CommandeResoudreIncident::executer() {
    return registre_.resoudre(idIncident_);
}

bool CommandeResoudreIncident::annuler() {
    return registre_.reinitialiserEtat(idIncident_, EtatIncident::EnCours);
}

} // namespace uin