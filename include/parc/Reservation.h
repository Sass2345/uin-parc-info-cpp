#pragma once
#include <string>
#include "parc/Creneau.h"
namespace parc {
enum class TypeUsager { Etudiant, Enseignant };
class Reservation {
public:
    Reservation(int id, int idUsager, TypeUsager type, int idPoste, Creneau creneau);
    int id() const noexcept { return id_; }
    int idUsager() const noexcept { return idUsager_; }
    TypeUsager typeUsager() const noexcept { return type_; }
    int idPoste() const noexcept { return idPoste_; }
    const Creneau& creneau() const noexcept { return creneau_; }
    bool active() const noexcept { return active_; }
    void annuler() noexcept { active_ = false; }
    std::string resume() const;
private:
    int id_;
    int idUsager_;
    TypeUsager type_;
    int idPoste_;
    Creneau creneau_;
    bool active_ = true;
};
}  // namespace parc