#pragma once
#include <string>

namespace parc {

struct Creneau {
    std::string date;  // "2026-12-20"
    int debutMin;      // minutes depuis minuit (8h00 = 480)
    int finMin;        // 10h00 = 600

    bool valide() const {
        return !date.empty() && debutMin >= 0 && finMin <= 24 * 60 &&
               debutMin < finMin;
    }
    bool chevauche(const Creneau& autre) const {
        return date == autre.date && debutMin < autre.finMin &&
               autre.debutMin < finMin;
    }
};

}  // namespace parc
