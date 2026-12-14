#include "uincampus/bourses/DemandeBourse.hpp"
#include <stdexcept>
#include <utility>
namespace uincampus::bourses {
DemandeBourse::DemandeBourse(std::string id, std::string matricule_etudiant, std::string id_programme, double moyenne, double revenu_foyer)
    : id_(std::move(id)), matricule_etudiant_(std::move(matricule_etudiant)), id_programme_(std::move(id_programme)), moyenne_(moyenne), revenu_foyer_(revenu_foyer) {
    if (id_.empty() || matricule_etudiant_.empty() || id_programme_.empty()) throw std::invalid_argument("Identifiants obligatoires");
    if (moyenne_ < 0.0 || moyenne_ > 20.0) throw std::invalid_argument("La moyenne doit etre comprise entre 0 et 20");
    if (revenu_foyer_ < 0.0) throw std::invalid_argument("Le revenu du foyer ne peut pas etre negatif");
}
const std::string& DemandeBourse::id() const noexcept { return id_; }
const std::string& DemandeBourse::matricule_etudiant() const noexcept { return matricule_etudiant_; }
const std::string& DemandeBourse::id_programme() const noexcept { return id_programme_; }
double DemandeBourse::moyenne() const noexcept { return moyenne_; }
double DemandeBourse::revenu_foyer() const noexcept { return revenu_foyer_; }
StatutDemande DemandeBourse::statut() const noexcept { return statut_; }
double DemandeBourse::montant_attribue() const noexcept { return montant_attribue_; }
double DemandeBourse::montant_verse() const noexcept { return montant_verse_; }
double DemandeBourse::reste_a_verser() const noexcept { return montant_attribue_ - montant_verse_; }
void DemandeBourse::definir_statut(StatutDemande nouveau_statut) { statut_ = nouveau_statut; }
void DemandeBourse::attribuer(double montant) {
    if (montant <= 0.0) throw std::invalid_argument("Le montant attribue doit etre positif");
    montant_attribue_ = montant;
    statut_ = StatutDemande::Attribuee;
}
void DemandeBourse::enregistrer_versement(double montant) {
    if (statut_ != StatutDemande::Attribuee && statut_ != StatutDemande::VersementPartiel) throw std::runtime_error("Versement impossible sur ce statut");
    if (montant <= 0.0 || montant > reste_a_verser() + 1e-6) throw std::invalid_argument("Montant de versement invalide");
    montant_verse_ += montant;
    statut_ = (reste_a_verser() <= 1e-6) ? StatutDemande::Cloturee : StatutDemande::VersementPartiel;
}
}
