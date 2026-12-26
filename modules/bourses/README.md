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
