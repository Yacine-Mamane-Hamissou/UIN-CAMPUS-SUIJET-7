#include "uincampus/bourses/StatistiquesBourses.hpp"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string_view>

namespace uincampus::bourses {
namespace {

std::string formater_csv_fr(std::string_view texte) {
    std::string out;
    out.reserve(texte.size() + 2);
    out.push_back('"');
    for (char c : texte) {
        if (c == '"') {
            out.push_back('"');
        }
        out.push_back(c);
    }
    out.push_back('"');
    return out;
}

std::string formater_nombre_fr(double valeur) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << valeur;
    std::string s = oss.str();
    for (char& c : s) {
        if (c == '.') {
            c = ',';
        }
    }
    return s;
}

std::string_view libelle_statut_csv(StatutDemande statut) {
    switch (statut) {
        case StatutDemande::Soumise: return "Soumise";
        case StatutDemande::Eligible: return "Eligible";
        case StatutDemande::Rejetee: return "Rejetee";
        case StatutDemande::Attribuee: return "Attribuee";
        case StatutDemande::VersementPartiel: return "VersementPartiel";
        case StatutDemande::Cloturee: return "Cloturee";
    }
    return "Inconnu";
}

} // namespace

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
    os << "=== Rapport Financier ===\n";
    os << "Programmes : " << b.nb_programmes << " | Demandes : " << b.nb_demandes << '\n';
    os << "Budget total : " << b.budget_total << '\n';
    os << "Budget engage : " << b.budget_engage << " (" << b.taux_execution_pourcent << "%)\n";
    os << "Budget disponible : " << b.budget_disponible << '\n';
    os << "Total verse : " << b.total_verse << " | Reste a verser : " << b.reste_a_verser << '\n';
    return os.str();
}

bool StatistiquesBourses::exporter_csv_fr(const GestionnaireBourses& gestionnaire,
                                          const std::filesystem::path& chemin_fichier) {
    if (chemin_fichier.has_parent_path()) {
        std::filesystem::create_directories(chemin_fichier.parent_path());
    }

    std::ofstream fichier(chemin_fichier, std::ios::binary | std::ios::trunc);
    if (!fichier.is_open()) {
        return false;
    }

    // BOM UTF-8 pour ouverture directe propre dans Excel FR
    fichier << "\xEF\xBB\xBF";

    fichier << "SECTION;ID;NOM_OU_MATRICULE;PROGRAMME_OU_NOTE;BUDGET_OU_REVENU;ENGAGE_OU_ATTRIBUE;DISPONIBLE_OU_VERSE;STATUT_OU_PLAFOND\n";

    for (const auto& p : gestionnaire.programmes()) {
        fichier << "PROGRAMME;"
                << formater_csv_fr(p.id()) << ';'
                << formater_csv_fr(p.nom()) << ';'
                << formater_nombre_fr(p.note_minimale()) << ';'
                << formater_nombre_fr(p.budget_total()) << ';'
                << formater_nombre_fr(p.budget_engage()) << ';'
                << formater_nombre_fr(p.budget_disponible()) << ';'
                << formater_nombre_fr(p.plafond_revenu()) << '\n';
    }

    for (const auto& d : gestionnaire.demandes()) {
        fichier << "DEMANDE;"
                << formater_csv_fr(d.id()) << ';'
                << formater_csv_fr(d.matricule_etudiant()) << ';'
                << formater_csv_fr(d.id_programme()) << ';'
                << formater_nombre_fr(d.revenu_foyer()) << ';'
                << formater_nombre_fr(d.montant_attribue()) << ';'
                << formater_nombre_fr(d.montant_verse()) << ';'
                << formater_csv_fr(libelle_statut_csv(d.statut())) << '\n';
    }

    return fichier.good();
}

} // namespace uincampus::bourses