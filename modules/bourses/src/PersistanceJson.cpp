#include "uincampus/bourses/PersistanceJson.hpp"

#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

namespace uincampus::bourses {
namespace {

void ecrire_chaine_json(std::ostream& out, std::string_view texte) {
    out << '"';
    for (const unsigned char c : texte) {
        switch (c) {
            case '"':  out << "\\\""; break;
            case '\\': out << "\\\\"; break;
            case '\b': out << "\\b"; break;
            case '\f': out << "\\f"; break;
            case '\n': out << "\\n"; break;
            case '\r': out << "\\r"; break;
            case '\t': out << "\\t"; break;
            default:
                if (c < 0x20) {
                    out << "\\u" << std::hex << std::setw(4) << std::setfill('0')
                        << static_cast<unsigned int>(c)
                        << std::dec << std::setfill(' ');
                } else {
                    out << static_cast<char>(c);
                }
                break;
        }
    }
    out << '"';
}

class LecteurJson {
public:
    explicit LecteurJson(std::string source) : source_(std::move(source)) {}

    DonneesBourses lire_donnees() {
        ignorer_espaces();
        attendre('{');

        DonneesBourses resultat;
        bool premier = true;
        ignorer_espaces();
        if (voir('}')) {
            ++pos_;
            return resultat;
        }

        while (true) {
            if (!premier) {
                attendre(',');
            }
            premier = false;

            const std::string cle = lire_chaine();
            ignorer_espaces();
            attendre(':');
            ignorer_espaces();

            if (cle == "programmes") {
                resultat.programmes = lire_programmes();
            } else if (cle == "demandes") {
                resultat.demandes = lire_demandes();
            } else {
                ignorer_valeur();
            }

            ignorer_espaces();
            if (voir('}')) {
                ++pos_;
                break;
            }
        }

        ignorer_espaces();
        if (pos_ != source_.size()) {
            throw std::runtime_error("JSON invalide : donnees inattendues apres la fin");
        }
        return resultat;
    }

private:
    std::string source_;
    std::size_t pos_{0};

    void ignorer_espaces() {
        while (pos_ < source_.size() &&
               std::isspace(static_cast<unsigned char>(source_[pos_]))) {
            ++pos_;
        }
    }

    [[nodiscard]] bool voir(char attendu) const noexcept {
        return pos_ < source_.size() && source_[pos_] == attendu;
    }

    void attendre(char attendu) {
        ignorer_espaces();
        if (pos_ >= source_.size() || source_[pos_] != attendu) {
            throw std::runtime_error(std::string("JSON invalide : attendu '") + attendu + "'");
        }
        ++pos_;
    }

    std::string lire_chaine() {
        ignorer_espaces();
        attendre('"');

        std::string valeur;
        while (pos_ < source_.size()) {
            const char c = source_[pos_++];
            if (c == '"') {
                return valeur;
            }
            if (c == '\\') {
                if (pos_ >= source_.size()) {
                    throw std::runtime_error("JSON invalide : sequence d'echappement incomplete");
                }
                const char esc = source_[pos_++];
                switch (esc) {
                    case '"':  valeur.push_back('"'); break;
                    case '\\': valeur.push_back('\\'); break;
                    case '/':  valeur.push_back('/'); break;
                    case 'b':  valeur.push_back('\b'); break;
                    case 'f':  valeur.push_back('\f'); break;
                    case 'n':  valeur.push_back('\n'); break;
                    case 'r':  valeur.push_back('\r'); break;
                    case 't':  valeur.push_back('\t'); break;
                    case 'u': {
                        if (pos_ + 4 > source_.size()) {
                            throw std::runtime_error("JSON invalide : \\u incomplet");
                        }
                        const std::string hex = source_.substr(pos_, 4);
                        pos_ += 4;
                        char* fin = nullptr;
                        const unsigned long code = std::strtoul(hex.c_str(), &fin, 16);
                        if (fin != hex.c_str() + 4) {
                            throw std::runtime_error("JSON invalide : sequence \\u invalide");
                        }
                        if (code <= 0x7F) {
                            valeur.push_back(static_cast<char>(code));
                        } else {
                            valeur.push_back('?');
                        }
                        break;
                    }
                    default:
                        throw std::runtime_error("JSON invalide : echappement inconnu");
                }
            } else {
                valeur.push_back(c);
            }
        }

        throw std::runtime_error("JSON invalide : chaine non fermee");
    }

    double lire_nombre() {
        ignorer_espaces();
        const std::size_t debut = pos_;
        if (pos_ < source_.size() && (source_[pos_] == '-' || source_[pos_] == '+')) {
            ++pos_;
        }
        bool a_chiffre = false;
        while (pos_ < source_.size() && std::isdigit(static_cast<unsigned char>(source_[pos_]))) {
            ++pos_;
            a_chiffre = true;
        }
        if (pos_ < source_.size() && source_[pos_] == '.') {
            ++pos_;
            while (pos_ < source_.size() && std::isdigit(static_cast<unsigned char>(source_[pos_]))) {
                ++pos_;
                a_chiffre = true;
            }
        }
        if (pos_ < source_.size() && (source_[pos_] == 'e' || source_[pos_] == 'E')) {
            ++pos_;
            if (pos_ < source_.size() && (source_[pos_] == '-' || source_[pos_] == '+')) {
                ++pos_;
            }
            while (pos_ < source_.size() && std::isdigit(static_cast<unsigned char>(source_[pos_]))) {
                ++pos_;
                a_chiffre = true;
            }
        }
        if (!a_chiffre) {
            throw std::runtime_error("JSON invalide : nombre attendu");
        }
        const std::string jeton = source_.substr(debut, pos_ - debut);
        char* fin = nullptr;
        const double val = std::strtod(jeton.c_str(), &fin);
        if (fin != jeton.c_str() + jeton.size()) {
            throw std::runtime_error("JSON invalide : conversion numerique impossible");
        }
        return val;
    }

    std::vector<EnregistrementProgramme> lire_programmes() {
        attendre('[');
        std::vector<EnregistrementProgramme> programmes;
        ignorer_espaces();
        if (voir(']')) {
            ++pos_;
            return programmes;
        }

        bool premier = true;
        while (true) {
            if (!premier) attendre(',');
            premier = false;
            programmes.push_back(lire_programme());
            ignorer_espaces();
            if (voir(']')) {
                ++pos_;
                break;
            }
        }
        return programmes;
    }

    EnregistrementProgramme lire_programme() {
        attendre('{');
        EnregistrementProgramme p;
        bool premier = true;
        ignorer_espaces();
        if (voir('}')) {
            ++pos_;
            return p;
        }

        while (true) {
            if (!premier) attendre(',');
            premier = false;
            const std::string cle = lire_chaine();
            ignorer_espaces();
            attendre(':');
            ignorer_espaces();

            if (cle == "id") p.id = lire_chaine();
            else if (cle == "nom") p.nom = lire_chaine();
            else if (cle == "budget_total") p.budget_total = lire_nombre();
            else if (cle == "budget_engage") p.budget_engage = lire_nombre();
            else if (cle == "note_minimale") p.note_minimale = lire_nombre();
            else if (cle == "plafond_revenu") p.plafond_revenu = lire_nombre();
            else ignorer_valeur();

            ignorer_espaces();
            if (voir('}')) {
                ++pos_;
                break;
            }
        }
        return p;
    }

    std::vector<EnregistrementDemande> lire_demandes() {
        attendre('[');
        std::vector<EnregistrementDemande> demandes;
        ignorer_espaces();
        if (voir(']')) {
            ++pos_;
            return demandes;
        }

        bool premier = true;
        while (true) {
            if (!premier) attendre(',');
            premier = false;
            demandes.push_back(lire_demande());
            ignorer_espaces();
            if (voir(']')) {
                ++pos_;
                break;
            }
        }
        return demandes;
    }

    EnregistrementDemande lire_demande() {
        attendre('{');
        EnregistrementDemande d;
        bool premier = true;
        ignorer_espaces();
        if (voir('}')) {
            ++pos_;
            return d;
        }

        while (true) {
            if (!premier) attendre(',');
            premier = false;
            const std::string cle = lire_chaine();
            ignorer_espaces();
            attendre(':');
            ignorer_espaces();

            if (cle == "id") d.id = lire_chaine();
            else if (cle == "matricule_etudiant") d.matricule_etudiant = lire_chaine();
            else if (cle == "id_programme") d.id_programme = lire_chaine();
            else if (cle == "moyenne") d.moyenne = lire_nombre();
            else if (cle == "revenu_foyer") d.revenu_foyer = lire_nombre();
            else if (cle == "statut") d.statut = lire_chaine();
            else if (cle == "montant_attribue") d.montant_attribue = lire_nombre();
            else if (cle == "montant_verse") d.montant_verse = lire_nombre();
            else ignorer_valeur();

            ignorer_espaces();
            if (voir('}')) {
                ++pos_;
                break;
            }
        }
        return d;
    }

    void ignorer_valeur() {
        ignorer_espaces();
        if (pos_ >= source_.size()) {
            throw std::runtime_error("JSON invalide : fin de fichier inattendue");
        }
        const char c = source_[pos_];
        if (c == '"') {
            (void)lire_chaine();
        } else if (c == '{') {
            ++pos_;
            ignorer_espaces();
            if (voir('}')) {
                ++pos_;
                return;
            }
            bool premier = true;
            while (true) {
                if (!premier) attendre(',');
                premier = false;
                (void)lire_chaine();
                attendre(':');
                ignorer_valeur();
                ignorer_espaces();
                if (voir('}')) {
                    ++pos_;
                    break;
                }
            }
        } else if (c == '[') {
            ++pos_;
            ignorer_espaces();
            if (voir(']')) {
                ++pos_;
                return;
            }
            bool premier = true;
            while (true) {
                if (!premier) attendre(',');
                premier = false;
                ignorer_valeur();
                ignorer_espaces();
                if (voir(']')) {
                    ++pos_;
                    break;
                }
            }
        } else if (source_.compare(pos_, 4, "true") == 0) {
            pos_ += 4;
        } else if (source_.compare(pos_, 5, "false") == 0) {
            pos_ += 5;
        } else if (source_.compare(pos_, 4, "null") == 0) {
            pos_ += 4;
        } else {
            (void)lire_nombre();
        }
    }
};

} // namespace

PersistanceJson::PersistanceJson(std::filesystem::path chemin_fichier)
    : chemin_fichier_(std::move(chemin_fichier)) {}

const std::filesystem::path& PersistanceJson::chemin() const noexcept {
    return chemin_fichier_;
}

bool PersistanceJson::sauvegarder(const DonneesBourses& donnees) const {
    if (chemin_fichier_.has_parent_path()) {
        std::filesystem::create_directories(chemin_fichier_.parent_path());
    }
    std::ofstream fichier(chemin_fichier_, std::ios::trunc);
    if (!fichier.is_open()) {
        return false;
    }

    fichier << std::fixed << std::setprecision(2);
    fichier << "{\n  \"programmes\": [";
    for (std::size_t i = 0; i < donnees.programmes.size(); ++i) {
        const auto& p = donnees.programmes[i];
        if (i > 0) fichier << ',';
        fichier << "\n    {\"id\": ";
        ecrire_chaine_json(fichier, p.id);
        fichier << ", \"nom\": ";
        ecrire_chaine_json(fichier, p.nom);
        fichier << ", \"budget_total\": " << p.budget_total
                << ", \"budget_engage\": " << p.budget_engage
                << ", \"note_minimale\": " << p.note_minimale
                << ", \"plafond_revenu\": " << p.plafond_revenu << "}";
    }
    fichier << "\n  ],\n  \"demandes\": [";
    for (std::size_t i = 0; i < donnees.demandes.size(); ++i) {
        const auto& d = donnees.demandes[i];
        if (i > 0) fichier << ',';
        fichier << "\n    {\"id\": ";
        ecrire_chaine_json(fichier, d.id);
        fichier << ", \"matricule_etudiant\": ";
        ecrire_chaine_json(fichier, d.matricule_etudiant);
        fichier << ", \"id_programme\": ";
        ecrire_chaine_json(fichier, d.id_programme);
        fichier << ", \"moyenne\": " << d.moyenne
                << ", \"revenu_foyer\": " << d.revenu_foyer
                << ", \"statut\": ";
        ecrire_chaine_json(fichier, d.statut);
        fichier << ", \"montant_attribue\": " << d.montant_attribue
                << ", \"montant_verse\": " << d.montant_verse << "}";
    }
    fichier << "\n  ]\n}\n";
    return fichier.good();
}

DonneesBourses PersistanceJson::charger() const {
    if (!std::filesystem::exists(chemin_fichier_)) {
        return {};
    }
    std::ifstream fichier(chemin_fichier_);
    if (!fichier.is_open()) {
        throw std::runtime_error("Impossible d'ouvrir le fichier JSON");
    }

    std::ostringstream tampon;
    tampon << fichier.rdbuf();
    LecteurJson lecteur(tampon.str());
    return lecteur.lire_donnees();
}

} // namespace uincampus::bourses