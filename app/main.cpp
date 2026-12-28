#include "uincampus/bourses/GestionnaireBourses.hpp"
#include "uincampus/bourses/StatistiquesBourses.hpp"
#include "uincampus/version.hpp"

#include <iostream>
#include <limits>
#include <string>
#include <string_view>

namespace {

std::string_view nom_statut(uincampus::bourses::StatutDemande s) {
    using uincampus::bourses::StatutDemande;
    switch (s) {
        case StatutDemande::Soumise: return "Soumise";
        case StatutDemande::Eligible: return "Eligible";
        case StatutDemande::Rejetee: return "Rejetee";
        case StatutDemande::Attribuee: return "Attribuee";
        case StatutDemande::VersementPartiel: return "VersementPartiel";
        case StatutDemande::Cloturee: return "Cloturee";
    }
    return "Inconnu";
}

void afficher_aide() {
    std::cout << "Usage: uin-campus [--aide | --version]\n"
              << "Options:\n"
              << "  --aide, -h     Affiche cette aide\n"
              << "  --version, -v  Affiche la version\n"
              << "Codes de retour: 0=succes, 1=erreur, 2=fin de saisie\n";
}

void vider_ligne() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

bool lire_ligne(std::string_view prompt, std::string& sortie) {
    std::cout << prompt;
    return static_cast<bool>(std::getline(std::cin, sortie));
}

bool lire_double(std::string_view prompt, double& valeur) {
    while (true) {
        std::cout << prompt;
        if (std::cin >> valeur) {
            vider_ligne();
            return true;
        }
        if (std::cin.eof()) return false;
        std::cout << "Saisie invalide : entrez un nombre.\n";
        vider_ligne();
    }
}

bool lire_int(std::string_view prompt, int& valeur) {
    while (true) {
        std::cout << prompt;
        if (std::cin >> valeur) {
            vider_ligne();
            return true;
        }
        if (std::cin.eof()) return false;
        std::cout << "Saisie invalide : entrez un entier.\n";
        vider_ligne();
    }
}

void afficher_menu() {
    std::cout << "\n=== UIN-Campus - Module Bourses (Sujet 7) ===\n"
              << "1. Ajouter un programme\n"
              << "2. Soumettre une demande\n"
              << "3. Evaluer l'eligibilite d'une demande\n"
              << "4. Attribuer une bourse\n"
              << "5. Enregistrer un versement\n"
              << "6. Lister programmes et demandes\n"
              << "7. Afficher le rapport financier\n"
              << "8. Lister les beneficiaires\n"
              << "9. Exporter CSV FR\n"
              << "0. Quitter\n";
}

} // namespace

int main(int argc, char** argv) {
    for (int i = 1; i < argc; ++i) {
        const std::string_view arg = argv[i];
        if (arg == "--aide" || arg == "-h") {
            afficher_aide();
            return 0;
        }
        if (arg == "--version" || arg == "-v") {
            std::cout << "UIN-Campus - Version " << uin::version() << "\n";
            return 0;
        }
        std::cerr << "Option inconnue : " << arg << "\n";
        afficher_aide();
        return 1;
    }

    std::cout << "UIN-Campus - Systeme de gestion academique (Version " << uin::version() << ")\n";
    uincampus::bourses::GestionnaireBourses gestionnaire;

    while (true) {
        afficher_menu();
        int choix = -1;
        if (!lire_int("Choix : ", choix)) {
            std::cout << "\nFin de saisie detectee.\n";
            return 2;
        }

        try {
            switch (choix) {
                case 0:
                    return 0;
                case 1: {
                    std::string id, nom;
                    double budget = 0.0, note_min = 0.0, plafond = 0.0;
                    if (!lire_ligne("ID programme (ex: P1) : ", id) ||
                        !lire_ligne("Nom programme : ", nom) ||
                        !lire_double("Budget total : ", budget) ||
                        !lire_double("Note minimale (0-20) : ", note_min) ||
                        !lire_double("Plafond revenu : ", plafond)) {
                        return 2;
                    }
                    uincampus::bourses::ProgrammeBourse prog{id, nom, budget, note_min, plafond};
                    gestionnaire.ajouter_programme(prog);
                    std::cout << "Programme ajoute.\n";
                    break;
                }
                case 2: {
                    std::string id, matricule, id_prog;
                    double moyenne = 0.0, revenu = 0.0;
                    if (!lire_ligne("ID demande (ex: D1) : ", id) ||
                        !lire_ligne("Matricule etudiant : ", matricule) ||
                        !lire_ligne("ID programme : ", id_prog) ||
                        !lire_double("Moyenne (0-20) : ", moyenne) ||
                        !lire_double("Revenu foyer : ", revenu)) {
                        return 2;
                    }
                    uincampus::bourses::DemandeBourse dem{id, matricule, id_prog, moyenne, revenu};
                    gestionnaire.soumettre_demande(dem);
                    std::cout << "Demande soumise.\n";
                    break;
                }
                case 3: {
                    std::string id;
                    if (!lire_ligne("ID demande a evaluer : ", id)) return 2;
                    const auto statut = gestionnaire.evaluer_demande(id);
                    std::cout << "Statut apres evaluation : " << nom_statut(statut) << "\n";
                    break;
                }
                case 4: {
                    std::string id;
                    double montant = 0.0;
                    if (!lire_ligne("ID demande : ", id) ||
                        !lire_double("Montant a attribuer : ", montant)) {
                        return 2;
                    }
                    gestionnaire.attribuer_bourse(id, montant);
                    std::cout << "Bourse attribuee.\n";
                    break;
                }
                case 5: {
                    std::string id;
                    double montant = 0.0;
                    if (!lire_ligne("ID demande : ", id) ||
                        !lire_double("Montant du versement : ", montant)) {
                        return 2;
                    }
                    gestionnaire.enregistrer_versement(id, montant);
                    std::cout << "Versement enregistre.\n";
                    break;
                }
                case 6: {
                    std::cout << "Programmes (" << gestionnaire.programmes().size() << ") :\n";
                    for (const auto& p : gestionnaire.programmes()) {
                        std::cout << "  - [" << p.id() << "] " << p.nom()
                                  << " | total=" << p.budget_total()
                                  << " | engage=" << p.budget_engage()
                                  << " | dispo=" << p.budget_disponible() << "\n";
                    }
                    std::cout << "Demandes (" << gestionnaire.demandes().size() << ") :\n";
                    for (const auto& d : gestionnaire.demandes()) {
                        std::cout << "  - [" << d.id() << "] etu=" << d.matricule_etudiant()
                                  << " prog=" << d.id_programme()
                                  << " moy=" << d.moyenne()
                                  << " statut=" << nom_statut(d.statut())
                                  << " reste=" << d.reste_a_verser() << "\n";
                    }
                    break;
                }
                case 7:
                    std::cout << "\n" << uincampus::bourses::StatistiquesBourses::generer_rapport_texte(gestionnaire);
                    break;
                case 8: {
                    const auto benef = uincampus::bourses::StatistiquesBourses::lister_beneficiaires(gestionnaire);
                    std::cout << "Beneficiaires (" << benef.size() << ") :\n";
                    for (const auto& m : benef) {
                        std::cout << "  - " << m << "\n";
                    }
                    break;
                }
                case 9: {
                    std::string chemin;
                    if (!lire_ligne("Chemin du fichier CSV (ex: exports/bourses_fr.csv) : ", chemin)) {
                        return 2;
                    }
                    if (chemin.empty()) {
                        chemin = "exports/bourses_fr.csv";
                    }
                    if (uincampus::bourses::StatistiquesBourses::exporter_csv_fr(gestionnaire, chemin)) {
                        std::cout << "Export CSV FR reussi : " << chemin << "\n";
                    } else {
                        std::cerr << "Echec de l'export CSV FR.\n";
                    }
                    break;
                }
                default:
                    std::cout << "Choix hors plage (0-9).\n";
                    break;
            }
        } catch (const std::exception& ex) {
            std::cerr << "Erreur metier : " << ex.what() << "\n";
        }
    }
}