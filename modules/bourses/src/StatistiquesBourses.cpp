#include "uincampus/bourses/StatistiquesBourses.hpp"
#include <algorithm>
#include <iomanip>
#include <sstream>
namespace uincampus::bourses {
BilanFinancier StatistiquesBourses::calculer(const GestionnaireBourses& gestionnaire) {
    BilanFinancier bilan;
    const auto& progs = gestionnaire.programmes();
    const auto& dems = gestionnaire.demandes();
    bilan.nb_programmes = progs.size();
    bilan.nb_demandes = dems.size();
    for (const auto& p : progs) {
        bilan.budget_total += p.budget_total();
        bilan.budget_engage += p.budget_engage();
    }
    bilan.budget_disponible = bilan.budget_total - bilan.budget_engage;
    for (const auto& d : dems) {
        bilan.total_verse += d.montant_verse();
        bilan.reste_a_verser += d.reste_a_verser();
        switch (d.statut()) {
            case StatutDemande::Eligible: ++bilan.nb_eligibles; break;
            case StatutDemande::Rejetee: ++bilan.nb_rejetees; break;
            case StatutDemande::Attribuee: ++bilan.nb_attribuees; break;
            case StatutDemande::VersementPartiel: ++bilan.nb_versement_partiel; break;
            case StatutDemande::Cloturee: ++bilan.nb_cloturees; break;
            default: break;
        }
    }
    if (bilan.budget_total > 0.0) {
        bilan.taux_execution_pourcent = (bilan.budget_engage / bilan.budget_total) * 100.0;
    }
    return bilan;
}
std::vector<std::string> StatistiquesBourses::lister_beneficiaires(const GestionnaireBourses& gestionnaire) {
    std::vector<std::string> beneficiaires;
    for (const auto& d : gestionnaire.demandes()) {
        if (d.statut() == StatutDemande::Attribuee || d.statut() == StatutDemande::VersementPartiel || d.statut() == StatutDemande::Cloturee) {
            if (std::find(beneficiaires.begin(), beneficiaires.end(), d.matricule_etudiant()) == beneficiaires.end()) {
                beneficiaires.push_back(d.matricule_etudiant());
            }
        }
    }
    return beneficiaires;
}
std::string StatistiquesBourses::generer_rapport_texte(const GestionnaireBourses& gestionnaire) {
    const auto b = calculer(gestionnaire);
    std::ostringstream os;
    os << std::fixed << std::setprecision(2);
    os << "=== Rapport Financier Bourses ===" << '\n';
    os << "Programmes : " << b.nb_programmes << " | Demandes : " << b.nb_demandes << '\n';
    os << "Budget total : " << b.budget_total << '\n';
    os << "Budget engage : " << b.budget_engage << " (" << b.taux_execution_pourcent << "%)" << '\n';
    os << "Budget disponible : " << b.budget_disponible << '\n';
    os << "Total verse : " << b.total_verse << " | Reste a verser : " << b.reste_a_verser << '\n';
    return os.str();
}
}
