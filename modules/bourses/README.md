# Module Bourses et Aides Sociales (Sujet 7)

Ce module isole toute la logique de gestion des bourses et aides sociales dans `modules/bourses/`, sans modifier le socle `UIN-CAMPUS`.

## Fonctionnalites
- **Modeles metier** : `ProgrammeBourse` et `DemandeBourse`.
- **Moteur de gestion** : `GestionnaireBourses` (eligibilite, anti-doublon, controle budgetaire, suivi des versements).
- **Persistance JSON** : `PersistanceJson::sauvegarder()` et `PersistanceJson::charger()`.
- **Statistiques financieres** : `StatistiquesBourses` (budget total, engage, verse, taux d'execution, liste des beneficiaires).
- **Tests automatises** : suite `CTest` dans `tests/test_bourses.cpp`.

## Compiler et lancer les tests
```bash
cmake -S modules/bourses -B build_bourses
cmake --build build_bourses
ctest --test-dir build_bourses --output-on-failure
```
## Équipe
- Yacine Mamane Hamissou — Conception, modèles métier, gestionnaire, persistance, livraison Git
- Amoumoune — Persistance (`charger()`), statistiques financières, tests unitaires

## Utilisation
```cmd
build\uin-campus.exe --aide
build\uin-campus.exe --version
```
Depuis le menu interactif, l'option `9` déclenche l'export CSV FR (`;` et BOM UTF-8).

## Jeux de données
- `modules/bourses/data/bourses_exemple.json` : exemple de programmes et demandes distinct du socle.

## État du projet
- Socle fonctionnel (`BRS-01` à `BRS-05`) et exigences `EF-C02`, `EF-C05`, `EF-C06`, `EF-C10` en place et testés (`test_bourses.exe` OK).
- Aucune modification du socle `UIN-Campus` (Annexe D : aucune).
- Documentation complète : `docs/conception.md` et `docs/rapport.md` (incluant la déclaration d'usage d'IA).