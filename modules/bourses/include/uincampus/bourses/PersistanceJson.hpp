#pragma once
#include <filesystem>
#include <string>
#include <vector>
namespace uincampus::bourses {
struct EnregistrementProgramme {
    std::string id;
    std::string nom;
    double budget_total{0.0};
    double budget_engage{0.0};
    double note_minimale{0.0};
    double plafond_revenu{0.0};
};
struct EnregistrementDemande {
    std::string id;
    std::string matricule_etudiant;
    std::string id_programme;
    double moyenne{0.0};
    double revenu_foyer{0.0};
    std::string statut;
    double montant_attribue{0.0};
    double montant_verse{0.0};
};
struct DonneesBourses {
    std::vector<EnregistrementProgramme> programmes;
    std::vector<EnregistrementDemande> demandes;
};
class PersistanceJson {
public:
    explicit PersistanceJson(std::filesystem::path chemin_fichier);
    [[nodiscard]] bool sauvegarder(const DonneesBourses& donnees) const;
    [[nodiscard]] DonneesBourses charger() const;
    [[nodiscard]] const std::filesystem::path& chemin() const noexcept;
private:
    std::filesystem::path chemin_fichier_;
};
}
