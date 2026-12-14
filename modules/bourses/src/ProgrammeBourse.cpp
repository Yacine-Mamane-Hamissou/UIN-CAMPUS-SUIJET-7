#include "uincampus/bourses/ProgrammeBourse.hpp"
#include <stdexcept>
#include <utility>
namespace uincampus::bourses {
ProgrammeBourse::ProgrammeBourse(std::string id, std::string nom, double budget_total, double note_minimale, double plafond_revenu)
    : id_(std::move(id)), nom_(std::move(nom)), budget_total_(budget_total), note_minimale_(note_minimale), plafond_revenu_(plafond_revenu) {
    if (id_.empty() || nom_.empty()) throw std::invalid_argument("ID et nom du programme obligatoires");
    if (budget_total_ <= 0.0) throw std::invalid_argument("Le budget total doit etre strictement positif");
    if (note_minimale_ < 0.0 || note_minimale_ > 20.0) throw std::invalid_argument("La note minimale doit etre comprise entre 0 et 20");
    if (plafond_revenu_ < 0.0) throw std::invalid_argument("Le plafond de revenu ne peut pas etre negatif");
}
const std::string& ProgrammeBourse::id() const noexcept { return id_; }
const std::string& ProgrammeBourse::nom() const noexcept { return nom_; }
double ProgrammeBourse::budget_total() const noexcept { return budget_total_; }
double ProgrammeBourse::budget_engage() const noexcept { return budget_engage_; }
double ProgrammeBourse::budget_disponible() const noexcept { return budget_total_ - budget_engage_; }
double ProgrammeBourse::note_minimale() const noexcept { return note_minimale_; }
double ProgrammeBourse::plafond_revenu() const noexcept { return plafond_revenu_; }
bool ProgrammeBourse::peut_engager(double montant) const noexcept {
    return montant > 0.0 && (budget_engage_ + montant <= budget_total_ + 1e-6);
}
void ProgrammeBourse::engager_montant(double montant) {
    if (montant <= 0.0) throw std::invalid_argument("Le montant a engager doit etre positif");
    if (!peut_engager(montant)) throw std::runtime_error("Budget du programme insuffisant");
    budget_engage_ += montant;
}
void ProgrammeBourse::liberer_montant(double montant) {
    if (montant <= 0.0 || montant > budget_engage_ + 1e-6) throw std::invalid_argument("Montant a liberer invalide");
    budget_engage_ -= montant;
    if (budget_engage_ < 0.0) budget_engage_ = 0.0;
}
}
