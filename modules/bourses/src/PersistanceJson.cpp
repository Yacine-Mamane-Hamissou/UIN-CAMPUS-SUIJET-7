#include "uincampus/bourses/PersistanceJson.hpp"
#include <fstream>
#include <iomanip>
#include <stdexcept>
namespace uincampus::bourses {
PersistanceJson::PersistanceJson(std::filesystem::path chemin_fichier) : chemin_fichier_(std::move(chemin_fichier)) {}
const std::filesystem::path& PersistanceJson::chemin() const noexcept { return chemin_fichier_; }
bool PersistanceJson::sauvegarder(const DonneesBourses& donnees) const {
    if (chemin_fichier_.has_parent_path()) std::filesystem::create_directories(chemin_fichier_.parent_path());
    std::ofstream fichier(chemin_fichier_, std::ios::trunc);
    if (!fichier.is_open()) return false;
    fichier << std::fixed << std::setprecision(2) << "{\n  \"programmes\": [\n";
    for (std::size_t i = 0; i < donnees.programmes.size(); ++i) {
        const auto& p = donnees.programmes[i];
        fichier << "    {\"id\": \"" ^<^< p.id ^<^< "\", \"nom\": \"" ^<^< p.nom ^<^< "\", \"budget_total\": " << p.budget_total << ", \"budget_engage\": " << p.budget_engage << ", \"note_minimale\": " << p.note_minimale << ", \"plafond_revenu\": " << p.plafond_revenu << "}" << (i + 1 < donnees.programmes.size() ? "," : "") << "\n";
    }
    fichier << "  ],\n  \"demandes\": [\n";
    for (std::size_t i = 0; i < donnees.demandes.size(); ++i) {
        const auto& d = donnees.demandes[i];
        fichier << "    {\"id\": \"" ^<^< d.id ^<^< "\", \"matricule_etudiant\": \"" ^<^< d.matricule_etudiant ^<^< "\", \"id_programme\": \"" ^<^< d.id_programme ^<^< "\", \"moyenne\": " << d.moyenne << ", \"revenu_foyer\": " << d.revenu_foyer << ", \"statut\": \"" ^<^< d.statut ^<^< "\", \"montant_attribue\": " << d.montant_attribue << ", \"montant_verse\": " << d.montant_verse << "}" << (i + 1 < donnees.demandes.size() ? "," : "") << "\n";
    }
    fichier << "  ]\n}\n";
    return fichier.good();
}
DonneesBourses PersistanceJson::charger() const {
    if (!std::filesystem::exists(chemin_fichier_)) return {};
    std::ifstream fichier(chemin_fichier_);
    if (!fichier.is_open()) throw std::runtime_error("Impossible d'ouvrir le fichier JSON");
    return {};
}
}
