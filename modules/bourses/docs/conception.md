\# Dossier de conception — Module Bourses et aides sociales (Sujet 7)



\*\*Équipe\*\* : Yacine Mamane Hamissou \& Amoumoune Almoustapha et habib daoura   

\*\*Université\*\* : Université Islamique du Niger (UIN) — Bachelor 2, 2026-2027  

\*\*Module\*\* : `uincampus\_bourses` (intégré sans modifier le socle `UIN-Campus`)



\## 1. Reformulation du sujet et périmètre retenu

Le module gère l'instruction des demandes de bourses et d'aides sociales (bourse d'excellence, bourse sociale, aide d'urgence) :

\- \*\*BRS-01\*\* : Définition des programmes d'aide (`ProgrammeBourse`) avec critères et budgets.

\- \*\*BRS-02\*\* : Dépôt de demandes (`DemandeBourse`) pour un étudiant identifié par son matricule.

\- \*\*BRS-03\*\* : Évaluation d'éligibilité (critères académiques, sociaux, administratifs) avec motifs de refus.

\- \*\*BRS-04\*\* : Classement, contrôle anti-doublon et attribution dans la limite du budget du programme.

\- \*\*BRS-05\*\* : Suivi des versements (échéancier mensuel).

\- \*\*Exigences communes\*\* : Persistance JSON (`EF-C02`), menu CLI (`EF-C05`), export CSV FR avec `;`, BOM UTF-8 et virgule décimale (`EF-C06`), options `--aide` et `--version` (`EF-C10`).



\## 2. Architecture et diagramme de classes (UML Mermaid)

```mermaid

classDiagram

&#x20;   class ProgrammeBourse {

&#x20;       +id

&#x20;       +nom

&#x20;       +budget\_total

&#x20;       +verifier\_eligibilite()

&#x20;   }

&#x20;   class DemandeBourse {

&#x20;       +id

&#x20;       +matricule\_etudiant

&#x20;       +id\_programme

&#x20;       +statut

&#x20;       +pieces

&#x20;   }

&#x20;   class GestionnaireBourses {

&#x20;       +programmes

&#x20;       +demandes

&#x20;       +evaluer\_demande()

&#x20;       +attribuer()

&#x20;       +enregistrer\_versement()

&#x20;   }

&#x20;   class PersistanceJson {

&#x20;       +sauvegarder()

&#x20;       +charger()

&#x20;   }

&#x20;   class StatistiquesBourses {

&#x20;       +calculer()

&#x20;       +lister\_beneficiaires()

&#x20;       +generer\_rapport\_texte()

&#x20;       +exporter\_csv\_fr()

&#x20;   }

&#x20;   GestionnaireBourses "1" \*-- "\*" ProgrammeBourse

&#x20;   GestionnaireBourses "1" \*-- "\*" DemandeBourse

&#x20;   PersistanceJson ..> GestionnaireBourses : serialise / deserialise

&#x20;   StatistiquesBourses ..> GestionnaireBourses : analyse / exporte

