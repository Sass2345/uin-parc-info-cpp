#include "parc/Reservation.h"
#include <stdexcept>
#include <string>
#include <utility>

namespace parc {

namespace {
std::string heure(int minutes) {
    const int h = minutes / 60;
    const int m = minutes % 60;
    return (h < 10 ? "0" : "") + std::to_string(h) + ":" +
           (m < 10 ? "0" : "") + std::to_string(m);
}
}  // namespace

Reservation::Reservation(int id, int idUsager, TypeUsager type, int idPoste,
                         Creneau creneau)
    : id_(id), idUsager_(idUsager), type_(type), idPoste_(idPoste),
      creneau_(std::move(creneau)) {
    if (id <= 0 || idUsager <= 0 || idPoste <= 0)
        throw std::invalid_argument("Identifiant invalide");
    if (!creneau_.valide())
        throw std::invalid_argument("Creneau invalide");
}

std::string Reservation::resume() const {
    return "Reservation #" + std::to_string(id_) + " | usager " +
           std::to_string(idUsager_) + " | poste " + std::to_string(idPoste_) +
           " | " + creneau_.date + " " + heure(creneau_.debutMin) + "-" +
           heure(creneau_.finMin) + (active_ ? "" : " [annulee]");
}

}  // namespace parc
