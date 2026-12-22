#pragma once
#include "uincampus/bourses/DemandeBourse.hpp"
#include "uincampus/bourses/ProgrammeBourse.hpp"
#include <string>
#include <vector>
namespace uincampus::bourses {
class GestionnaireBourses {
public:
    void ajouter_programme(const ProgrammeBourse& programme);
    void soumettre_demande(const DemandeBourse& demande);
    [[nodiscard]] bool est_eligible(const std::string& id_demande) const;
    StatutDemande evaluer_demande(const std::string& id_demande);
    void attribuer_bourse(const std::string& id_demande, double montant);
    void enregistrer_versement(const std::string& id_demande, double montant);
    [[nodiscard]] const ProgrammeBourse& trouver_programme(const std::string& id_programme) const;
    [[nodiscard]] const DemandeBourse& trouver_demande(const std::string& id_demande) const;
    [[nodiscard]] const std::vector<ProgrammeBourse>& programmes() const noexcept;
    [[nodiscard]] const std::vector<DemandeBourse>& demandes() const noexcept;
private:
    [[nodiscard]] ProgrammeBourse& trouver_programme_mutable(const std::string& id_programme);
    [[nodiscard]] DemandeBourse& trouver_demande_mutable(const std::string& id_demande);
    [[nodiscard]] bool a_deja_une_attribution(const std::string& matricule_etudiant, const std::string& id_programme) const;
    std::vector<ProgrammeBourse> programmes_;
    std::vector<DemandeBourse> demandes_;
};
}
