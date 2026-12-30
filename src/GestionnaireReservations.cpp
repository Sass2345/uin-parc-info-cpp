#include "parc/GestionnaireReservations.h"

namespace parc {

int quotaMax(TypeUsager type) {
    return type == TypeUsager::Etudiant ? 2 : 5;
}

int GestionnaireReservations::nombreActives(int idUsager) const {
    int n = 0;
    for (const auto& r : reservations_)
        if (r.active() && r.idUsager() == idUsager) ++n;
    return n;
}

Resultat GestionnaireReservations::ajouter(const Reservation& nouvelle) {
    for (const auto& r : reservations_) {
        if (!r.active() || !r.creneau().chevauche(nouvelle.creneau())) continue;
        if (r.idPoste() == nouvelle.idPoste()) return Resultat::ConflitPoste;
        if (r.idUsager() == nouvelle.idUsager()) return Resultat::ConflitUsager;
    }
    if (nombreActives(nouvelle.idUsager()) >= quotaMax(nouvelle.typeUsager()))
        return Resultat::QuotaDepasse;

    reservations_.push_back(nouvelle);
    return Resultat::Ok;
}

bool GestionnaireReservations::annuler(int idReservation) {
    for (auto& r : reservations_) {
        if (r.id() == idReservation && r.active()) {
            r.annuler();
            return true;
        }
    }
    return false;
}

}  // namespace parc
