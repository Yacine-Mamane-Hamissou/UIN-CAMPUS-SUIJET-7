#pragma once
#include "uincampus/bourses/GestionnaireBourses.hpp"
#include <filesystem>
#include <cstddef>
#include <string>
#include <vector>
namespace uincampus::bourses {
struct BilanFinancier {
    double budget_total{0.0};
    double budget_engage{0.0};
    double budget_disponible{0.0};
    double total_verse{0.0};
    double reste_a_verser{0.0};
    double taux_execution_pourcent{0.0};
    std::size_t nb_programmes{0};
    std::size_t nb_demandes{0};
    std::size_t nb_eligibles{0};
    std::size_t nb_rejetees{0};
    std::size_t nb_attribuees{0};
    std::size_t nb_versement_partiel{0};
    std::size_t nb_cloturees{0};
};
class StatistiquesBourses {
public:
    [[nodiscard]] static BilanFinancier calculer(const GestionnaireBourses& gestionnaire);
    [[nodiscard]] static std::vector<std::string> lister_beneficiaires(const GestionnaireBourses& gestionnaire);
    [[nodiscard]] static std::string generer_rapport_texte(const GestionnaireBourses& gestionnaire);
    [[nodiscard]] static bool exporter_csv_fr(const GestionnaireBourses& gestionnaire,
                                             const std::filesystem::path& chemin_fichier);
};
}
