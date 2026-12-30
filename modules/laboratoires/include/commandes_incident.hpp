#pragma once

#include <memory>
#include <utility>
#include <vector>

namespace uin {

class RegistreIncidents;

class ICommandeIncident {
public:
    virtual ~ICommandeIncident() = default;
    [[nodiscard]] virtual bool executer() = 0;
    [[nodiscard]] virtual bool annuler() = 0;
};

class CommandePrendreEnCharge final : public ICommandeIncident {
public:
    CommandePrendreEnCharge(RegistreIncidents& registre, int idIncident) noexcept;
    bool executer() override;
    bool annuler() override;

private:
    RegistreIncidents& registre_;
    int idIncident_{};
};

class CommandeResoudreIncident final : public ICommandeIncident {
public:
    CommandeResoudreIncident(RegistreIncidents& registre, int idIncident) noexcept;
    bool executer() override;
    bool annuler() override;

private:
    RegistreIncidents& registre_;
    int idIncident_{};
};

class HistoriqueCommandes {
public:
    bool executer(std::unique_ptr<ICommandeIncident> cmd) {
        if (!cmd || !cmd->executer()) {
            return false;
        }
        faites_.push_back(std::move(cmd));
        annulees_.clear();
        return true;
    }

    bool annulerDerniere() {
        if (faites_.empty()) {
            return false;
        }
        auto cmd = std::move(faites_.back());
        faites_.pop_back();
        if (!cmd->annuler()) {
            return false;
        }
        annulees_.push_back(std::move(cmd));
        return true;
    }

    bool retablirDerniere() {
        if (annulees_.empty()) {
            return false;
        }
        auto cmd = std::move(annulees_.back());
        annulees_.pop_back();
        if (!cmd->executer()) {
            return false;
        }
        faites_.push_back(std::move(cmd));
        return true;
    }

private:
    std::vector<std::unique_ptr<ICommandeIncident>> faites_;
    std::vector<std::unique_ptr<ICommandeIncident>> annulees_;
};

} // namespace uin