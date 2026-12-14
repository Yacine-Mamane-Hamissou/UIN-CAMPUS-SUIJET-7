#pragma once
#include <string>
namespace uincampus::bourses {
class ProgrammeBourse {
public:
    ProgrammeBourse(std::string id, std::string nom, double budget_total, double note_minimale, double plafond_revenu);
    [[nodiscard]] const std::string& id() const noexcept;
    [[nodiscard]] const std::string& nom() const noexcept;
    [[nodiscard]] double budget_total() const noexcept;
    [[nodiscard]] double budget_engage() const noexcept;
    [[nodiscard]] double budget_disponible() const noexcept;
    [[nodiscard]] double note_minimale() const noexcept;
    [[nodiscard]] double plafond_revenu() const noexcept;
    [[nodiscard]] bool peut_engager(double montant) const noexcept;
    void engager_montant(double montant);
    void liberer_montant(double montant);
private:
    std::string id_;
    std::string nom_;
    double budget_total_{0.0};
    double budget_engage_{0.0};
    double note_minimale_{0.0};
    double plafond_revenu_{0.0};
};
}
