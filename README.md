# uin-parc-info-cpp
Projet intégrateur C++ - Module Laboratoires (Sujet 9) sur le socle UIN-Campus
# UIN-Campus Module Laboratoires

Module de domaine **Laboratoires et parc informatique** (Sujet 9) pour **UIN-Campus** en C++20/C++23.
Il gère les laboratoires, les postes informatiques, les logiciels installés, les réservations (séances de TP d'une UE du socle ou postes étudiants) avec contrôle des conflits et quotas, ainsi que le suivi des incidents et les patrons de conception (`Observer`, `Command`).
Le module étend le socle `UIN-Campus` sans le modifier (règle d'or).

## Équipe et répartition des tâches

Chaque membre contribue au code, aux tests et à la documentation, et les rôles tournent entre les jalons.

| Membre | Domaine / tâches principales | Rôle jalon 1 / 2 |
| :--- | :--- | :--- |
| `[Issaka Ridouane - Membre 1]` | `Poste`, `Logiciel`, `Laboratoire` (états, caractéristiques, logiciels requis, disponibilité) | Responsable de conception |
| `[Seydou Roro Abdoul Raouf- Membre 2]` | `Reservation` et lien avec les usagers du socle (`Etudiant`, `Enseignant`, quotas, conflits, persistance/CLI) | Responsable de livraison |
| `[Hassane Abdoulaye Hassane - Membre 3]` | `Incident` (cycle de vie, suivi) et patrons de conception (`Observer`, `Command`), tests et qualité | Responsable qualité |

## Prérequis

* CMake 3.28+
* Ninja
* GCC 14+ ou Clang 18+ (norme C++20 / C++23)

## Construction et tests

```bash
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
