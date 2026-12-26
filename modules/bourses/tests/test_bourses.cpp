#include "uincampus/bourses/GestionnaireBourses.hpp"
#include "uincampus/bourses/PersistanceJson.hpp"
#include "uincampus/bourses/StatistiquesBourses.hpp"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <iostream>
using namespace uincampus::bourses;
static bool presque_egal(double a, double b) {
    return std::fabs(a - b) < 1e-6;
}
int main() {
    GestionnaireBourses g;
    ProgrammeBourse p("P1", "Excellence", 100000.0, 14.0, 500000.0);
    g.ajouter_programme(p);
    DemandeBourse d1("D1", "ETU001", "P1", 16.0, 200000.0);
    DemandeBourse d2("D2", "ETU002", "P1", 11.0, 200000.0);
    assert(g.deposer_demande(d1) == true);
    assert(g.deposer_demande(d2) == true);
    assert(g.evaluer_demande("D1") == StatutDemande::Eligible);
    assert(g.evaluer_demande("D2") == StatutDemande::Rejetee);
    assert(g.attribuer_bourse("D1", 50000.0) == true);
    assert(g.enregistrer_versement("D1", 20000.0) == true);
    assert(g.enregistrer_versement("D1", 30000.0) == true);
    const auto bilan = StatistiquesBourses::calculer(g);
    assert(presque_egal(bilan.budget_total, 100000.0));
    assert(presque_egal(bilan.budget_engage, 50000.0));
    assert(presque_egal(bilan.total_verse, 50000.0));
    assert(presque_egal(bilan.taux_execution_pourcent, 50.0));
    DonneesBourses donnees;
    donnees.programmes.push_back({"P1", "Excellence", 100000.0, 50000.0, 14.0, 500000.0});
    donnees.demandes.push_back({"D1", "ETU001", "P1", 16.0, 200000.0, "Cloturee", 50000.0, 50000.0});
    const std::string fichier_tmp = "test_bourses_tmp.json";
    assert(PersistanceJson::sauvegarder(fichier_tmp, donnees) == true);
    const auto charge = PersistanceJson::charger(fichier_tmp);
    assert(charge.programmes.size() == 1);
    assert(charge.demandes.size() == 1);
    std::remove(fichier_tmp.c_str());
    std::cout << "Tous les tests bourses ont reussi !" << std::endl;
    return 0;
}
