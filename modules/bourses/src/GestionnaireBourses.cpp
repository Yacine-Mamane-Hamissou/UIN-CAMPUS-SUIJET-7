#include "uincampus/bourses/GestionnaireBourses.hpp"
#include <algorithm>
#include <stdexcept>
namespace uincampus::bourses {
void GestionnaireBourses::ajouter_programme(const ProgrammeBourse& programme) {
    for (const auto& p : programmes_) {
        if (p.id() == programme.id()) throw std::invalid_argument("Un programme avec cet ID existe deja");
    }
    programmes_.push_back(programme);
}
void GestionnaireBourses::soumettre_demande(const DemandeBourse& demande) {
    (void)trouver_programme(demande.id_programme());
    for (const auto& d : demandes_) {
        if (d.id() == demande.id()) throw std::invalid_argument("Une demande avec cet ID existe deja");
    }
    demandes_.push_back(demande);
}
bool GestionnaireBourses::est_eligible(const std::string& id_demande) const {
    const auto& demande = trouver_demande(id_demande);
    const auto& programme = trouver_programme(demande.id_programme());
    return demande.moyenne() >= programme.note_minimale() && demande.revenu_foyer() <= programme.plafond_revenu();
}
StatutDemande GestionnaireBourses::evaluer_demande(const std::string& id_demande) {
    auto& demande = trouver_demande_mutable(id_demande);
    if (demande.statut() != StatutDemande::Soumise) throw std::runtime_error("Seule une demande soumise peut etre evaluee");
    const bool eligible = est_eligible(id_demande) && !a_deja_une_attribution(demande.matricule_etudiant(), demande.id_programme());
    demande.definir_statut(eligible ? StatutDemande::Eligible : StatutDemande::Rejetee);
    return demande.statut();
}
void GestionnaireBourses::attribuer_bourse(const std::string& id_demande, double montant) {
    auto& demande = trouver_demande_mutable(id_demande);
    if (demande.statut() != StatutDemande::Eligible) throw std::runtime_error("La demande doit etre eligible avant attribution");
    if (a_deja_une_attribution(demande.matricule_etudiant(), demande.id_programme())) throw std::runtime_error("Doublon d'attribution interdit pour cet etudiant sur ce programme");
    auto& programme = trouver_programme_mutable(demande.id_programme());
    programme.engager_montant(montant);
    demande.attribuer(montant);
}
void GestionnaireBourses::enregistrer_versement(const std::string& id_demande, double montant) {
    auto& demande = trouver_demande_mutable(id_demande);
    demande.enregistrer_versement(montant);
}
const ProgrammeBourse& GestionnaireBourses::trouver_programme(const std::string& id_programme) const {
    for (const auto& p : programmes_) {
        if (p.id() == id_programme) return p;
    }
    throw std::out_of_range("Programme introuvable");
}
const DemandeBourse& GestionnaireBourses::trouver_demande(const std::string& id_demande) const {
    for (const auto& d : demandes_) {
        if (d.id() == id_demande) return d;
    }
    throw std::out_of_range("Demande introuvable");
}
const std::vector<ProgrammeBourse>& GestionnaireBourses::programmes() const noexcept { return programmes_; }
const std::vector<DemandeBourse>& GestionnaireBourses::demandes() const noexcept { return demandes_; }
ProgrammeBourse& GestionnaireBourses::trouver_programme_mutable(const std::string& id_programme) {
    for (auto& p : programmes_) {
        if (p.id() == id_programme) return p;
    }
    throw std::out_of_range("Programme introuvable");
}
DemandeBourse& GestionnaireBourses::trouver_demande_mutable(const std::string& id_demande) {
    for (auto& d : demandes_) {
        if (d.id() == id_demande) return d;
    }
    throw std::out_of_range("Demande introuvable");
}
bool GestionnaireBourses::a_deja_une_attribution(const std::string& matricule_etudiant, const std::string& id_programme) const {
    return std::any_of(demandes_.begin(), demandes_.end(), [&](const DemandeBourse& d) {
        return d.matricule_etudiant() == matricule_etudiant && d.id_programme() == id_programme &&
               (d.statut() == StatutDemande::Attribuee || d.statut() == StatutDemande::VersementPartiel || d.statut() == StatutDemande::Cloturee);
    });
}
}
