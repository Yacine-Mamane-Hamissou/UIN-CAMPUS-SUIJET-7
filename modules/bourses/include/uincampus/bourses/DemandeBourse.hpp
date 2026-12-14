#pragma once
#include <string>
namespace uincampus::bourses {
enum class StatutDemande { Soumise, Eligible, Rejetee, Attribuee, VersementPartiel, Cloturee };
class DemandeBourse {
public:
    DemandeBourse(std::string id, std::string matricule_etudiant, std::string id_programme, double moyenne, double revenu_foyer);
    [[nodiscard]] const std::string& id() const noexcept;
    [[nodiscard]] const std::string& matricule_etudiant() const noexcept;
    [[nodiscard]] const std::string& id_programme() const noexcept;
    [[nodiscard]] double moyenne() const noexcept;
    [[nodiscard]] double revenu_foyer() const noexcept;
    [[nodiscard]] StatutDemande statut() const noexcept;
    [[nodiscard]] double montant_attribue() const noexcept;
    [[nodiscard]] double montant_verse() const noexcept;
    [[nodiscard]] double reste_a_verser() const noexcept;
    void definir_statut(StatutDemande nouveau_statut);
    void attribuer(double montant);
    void enregistrer_versement(double montant);
private:
    std::string id_;
    std::string matricule_etudiant_;
    std::string id_programme_;
    double moyenne_{0.0};
    double revenu_foyer_{0.0};
    StatutDemande statut_{StatutDemande::Soumise};
    double montant_attribue_{0.0};
    double montant_verse_{0.0};
};
}
