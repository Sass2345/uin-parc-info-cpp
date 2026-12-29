#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include "parc/GestionnaireReservations.h"

#define CHECK(cond)                                                      \
    do {                                                                 \
        if (!(cond)) {                                                   \
            std::cerr << "ECHEC ligne " << __LINE__ << ": " #cond "\n";  \
            std::exit(1);                                                \
        }                                                                \
    } while (0)

using namespace parc;

int main() {
    GestionnaireReservations g;
    const Creneau matin{"2026-12-20", 480, 600};   // 8h-10h
    const Creneau milieu{"2026-12-20", 540, 660};  // 9h-11h (chevauche matin)
    const Creneau soir{"2026-12-20", 840, 960};    // 14h-16h
    const Creneau autreJour{"2026-12-21", 480, 600};

    // Reservation valide
    CHECK(g.ajouter({1, 1, TypeUsager::Etudiant, 10, matin}) == Resultat::Ok);

    // Meme poste, creneau qui chevauche -> conflit de poste
    CHECK(g.ajouter({2, 2, TypeUsager::Etudiant, 10, milieu}) == Resultat::ConflitPoste);

    // Meme usager, autre poste, creneau qui chevauche -> conflit d'usager
    CHECK(g.ajouter({3, 1, TypeUsager::Etudiant, 11, milieu}) == Resultat::ConflitUsager);

    // Quota etudiant = 2
    CHECK(g.ajouter({4, 1, TypeUsager::Etudiant, 10, soir}) == Resultat::Ok);
    CHECK(g.ajouter({5, 1, TypeUsager::Etudiant, 10, autreJour}) == Resultat::QuotaDepasse);

    // Quotas par type d'usager
    CHECK(quotaMax(TypeUsager::Etudiant) == 2);
    CHECK(quotaMax(TypeUsager::Enseignant) == 5);

    // Annulation : libere le quota et le poste
    CHECK(g.annuler(1));
    CHECK(!g.annuler(1));    // deja annulee
    CHECK(!g.annuler(999));  // inexistante
    CHECK(g.nombreActives(1) == 1);
    CHECK(g.ajouter({6, 2, TypeUsager::Etudiant, 10, matin}) == Resultat::Ok);

    // Texte de resume
    Reservation r(7, 3, TypeUsager::Enseignant, 4, matin);
    CHECK(r.resume() == "Reservation #7 | usager 3 | poste 4 | 2026-12-20 08:00-10:00");
    r.annuler();
    CHECK(r.resume() == "Reservation #7 | usager 3 | poste 4 | 2026-12-20 08:00-10:00 [annulee]");

    // Donnees invalides
    bool erreur = false;
    try { Reservation(0, 1, TypeUsager::Etudiant, 1, matin); }
    catch (const std::invalid_argument&) { erreur = true; }
    CHECK(erreur);

    erreur = false;
    try { Reservation(1, 1, TypeUsager::Etudiant, 1, Creneau{"2026-12-20", 600, 480}); }
    catch (const std::invalid_argument&) { erreur = true; }
    CHECK(erreur);

    std::cout << "Tous les tests passent.\n";
    return 0;
}
