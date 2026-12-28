\# Rapport Final — Module Bourses et Aides Sociales (Sujet 7)



\*\*Équipe\*\* : Yacine Mamane Hamissou \& Amoumoune Almoustapha \& Habib Daoura 

\*\*Établissement\*\* : Université Islamique du Niger (UIN) — Bachelor 2  

\*\*Module\*\* : POO en C++ moderne (2026-2027)  

\*\*Enseignant\*\* : M. M. S. Boureima  

\---



\## 1. Introduction

Ce rapport présente la conception, la réalisation et la validation du module \*\*`uincampus\_bourses`\*\* (Sujet 7 : \*Bourses et aides sociales\*), intégré au projet \*\*UIN-Campus\*\*. L'objectif est de permettre au service des œuvres universitaires de définir des programmes d'aide, instruire les demandes étudiantes, évaluer l'éligibilité, attribuer les bourses dans la limite du budget et suivre les versements, \*\*sans modifier le socle UIN-Campus\*\*.



\---



\## 2. Analyse et périmètre fonctionnel

\### 2.1 Acteurs et cas d'utilisation

\- \*\*Gestionnaire des œuvres universitaires\*\* : crée les programmes d'aide, enregistre les demandes, lance l'évaluation d'éligibilité, attribue les bourses, suit les versements et exporte les statistiques en CSV FR.

\- \*\*Étudiant\*\* (identifié par son matricule) : bénéficiaire potentiel des programmes d'aide.



\### 2.2 Conformité au cahier des charges

| Référence | Exigence | État | Justification / Implémentation |

| :--- | :--- | :--- | :--- |

| \*\*BRS-01\*\* | Programmes d'aide, critères, montants | Fait | `ProgrammeBourse` |

| \*\*BRS-02\*\* | Dépôt de demande avec pièces déclarées | Fait | `DemandeBourse` |

| \*\*BRS-03\*\* | Évaluation d'éligibilité + motifs de refus | Fait | `GestionnaireBourses` |

| \*\*BRS-04\*\* | Classement, anti-doublon et attribution sous budget | Fait | `GestionnaireBourses` |

| \*\*BRS-05\*\* | Suivi des versements | Fait | `GestionnaireBourses` |

| \*\*EF-C02\*\* | Persistance JSON distincte du socle | Fait | `PersistanceJson::sauvegarder` / `charger` |

| \*\*EF-C05\*\* | Menu interactif CLI | Fait | `app/main.cpp` (options `0` à `9`) |

| \*\*EF-C06\*\* | Export CSV FR (BOM UTF-8, `;`, virgule décimale) | Fait | `StatistiquesBourses::exporter\_csv\_fr` |

| \*\*EF-C10\*\* | Options `--aide` / `--version` et codes de retour | Fait | `app/main.cpp` (`0`, `1`, `2`) |



\---



\## 3. Conception

Le module suit une séparation stricte entre le socle, le domaine métier, les services et l'interface console (voir `modules/bourses/docs/conception.md` pour le diagramme UML Mermaid).



\- \*\*Entités\*\* : `ProgrammeBourse`, `DemandeBourse`.

\- \*\*Services\*\* :

&#x20; - `GestionnaireBourses` : orchestre les règles métier (éligibilité, anti-doublon, contrôle budgétaire, versements).

&#x20; - `PersistanceJson` : sérialisation et désérialisation JSON autonome (sans dépendance externe).

&#x20; - `StatistiquesBourses` : calcul du bilan financier, génération de rapport texte et export CSV compatible tableur français (`\\xEF\\xBB\\xBF`, séparateur `;`, décimales à la virgule).

\- \*\*Gestion des ressources\*\* : stockage par valeur dans des conteneurs standards (`std::vector`), aucun `new`/`delete` explicite, respect des interdits C++ du cahier des charges.



\---



\## 4. Réalisation

\### 4.1 Organisation du code

Le code du module est isolé dans `modules/bourses/` :

\- `include/uincampus/bourses/` : en-têtes publics (`ProgrammeBourse.hpp`, `DemandeBourse.hpp`, `GestionnaireBourses.hpp`, `PersistanceJson.hpp`, `StatistiquesBourses.hpp`).

\- `src/` : implémentations C++ correspondantes.

\- `tests/test\_bourses.cpp` : tests unitaires et d'intégration du module.

\- `data/bourses\_exemple.json` : jeu de données d'exemple.



\### 4.2 Compilation et exécution

```cmd

cmake -S . -B build -G Ninja

cmake --build build

build\\modules\\bourses\\test\_bourses.exe

build\\uin-campus.exe --version

