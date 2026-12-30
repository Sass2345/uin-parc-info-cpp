#pragma once
#include <vector>
#include "parc/Reservation.h"

namespace parc {

enum class Resultat { Ok, ConflitPoste, ConflitUsager, QuotaDepasse };

int quotaMax(TypeUsager type);

class GestionnaireReservations {
public:
    Resultat ajouter(const Reservation& r);
    bool annuler(int idReservation);
    int nombreActives(int idUsager) const;
    const std::vector<Reservation>& toutes() const noexcept { return reservations_; }

private:
    std::vector<Reservation> reservations_;
};

}  // namespace parc
