#pragma once

#include <cstddef>
#include <functional>
#include <string>
#include <utility>
#include <vector>

namespace uin {

struct EvenementIncident {
    int idIncident{};
    std::string codePoste;
    std::string message;
};

using CallbackIncident = std::function<void(const EvenementIncident&)>;

class ObservateurIncidents;

class AbonnementIncident {
public:
    AbonnementIncident() = default;
    AbonnementIncident(ObservateurIncidents* source, std::size_t id) noexcept
        : source_(source), id_(id), actif_(source != nullptr) {}

    ~AbonnementIncident() { reset(); }

    AbonnementIncident(const AbonnementIncident&) = delete;
    AbonnementIncident& operator=(const AbonnementIncident&) = delete;

    AbonnementIncident(AbonnementIncident&& other) noexcept
        : source_(std::exchange(other.source_, nullptr)),
          id_(std::exchange(other.id_, 0)),
          actif_(std::exchange(other.actif_, false)) {}

    AbonnementIncident& operator=(AbonnementIncident&& other) noexcept {
        if (this != &other) {
            reset();
            source_ = std::exchange(other.source_, nullptr);
            id_ = std::exchange(other.id_, 0);
            actif_ = std::exchange(other.actif_, false);
        }
        return *this;
    }

    void reset() noexcept;
    [[nodiscard]] bool actif() const noexcept { return actif_; }

private:
    ObservateurIncidents* source_{nullptr};
    std::size_t id_{0};
    bool actif_{false};
};

class ObservateurIncidents {
public:
    [[nodiscard]] AbonnementIncident abonner(CallbackIncident cb) {
        const std::size_t id = ++dernierId_;
        abonnes_.push_back(Entree{id, true, std::move(cb)});
        return AbonnementIncident{this, id};
    }

    void desabonner(std::size_t id) noexcept {
        for (auto& e : abonnes_) {
            if (e.id == id) {
                e.actif = false;
                break;
            }
        }
    }

    void notifier(const EvenementIncident& ev) const {
        for (const auto& e : abonnes_) {
            if (e.actif && e.cb) {
                e.cb(ev);
            }
        }
    }

private:
    struct Entree {
        std::size_t id{};
        bool actif{true};
        CallbackIncident cb;
    };

    std::size_t dernierId_{0};
    std::vector<Entree> abonnes_;
};

inline void AbonnementIncident::reset() noexcept {
    if (actif_ && source_ != nullptr) {
        source_->desabonner(id_);
    }
    source_ = nullptr;
    actif_ = false;
}

} // namespace uin