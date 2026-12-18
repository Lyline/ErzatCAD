# US A0 — Socle projet

## Objectif

Mettre en place l'infrastructure de développement complète avant toute fonctionnalité métier :
dépôt gitflow, build CMake, dépendances Conan, squelette `domain/`, premier test vert, exécution
locale build + tests + couverture.

## Plan d'implémentation

- Dépôt : `main` + `develop`, branche `feature/A0-socle-projet`.
- `CMakeLists.txt` racine (C++20, presets Conan, générateur VS 2022 en local et en CI).
- `conanfile.txt` : OCCT 8.0.1 (→ 8.0.2 dès recette publiée), GoogleTest, cwt-cucumber,
  versions figées. Qt 6.8.5 retiré temporairement (fallback §9 : pas de binaire précompilé,
  à remettre au début de la phase C).
- `domain/` : bibliothèque `erzatcad_domain`, aucune dépendance Qt.
- `domain/tests/` : cibles GoogleTest et cwt-cucumber enregistrées dans CTest.
- Couverture : OpenCppCoverage (natif MSVC), seuil 100 % lignes sur `domain`.

## User stories (Gherkin)

```gherkin
Feature: Socle projet

  Scenario: Le socle se construit et se teste
    Given le dépôt est configuré avec main et develop
    When j'exécute cmake --build et ctest
    Then la compilation réussit sans erreur
    And tous les tests CTest passent
```

### Statut de ce scénario : critère d'acceptation, pas test automatisé

Convention projet (arrêtée à l'A0) : chaque US a son Gherkin, mais tous les scénarios ne sont
pas des tests automatisés. Les scénarios qui décrivent un **comportement métier** sont
implémentés en steps cwt-cucumber (`@metier`, puis `@gui` en phase C). Les scénarios qui
décrivent un **processus** (construction, déploiement) sont des critères de recette vérifiés
par d'autres moyens — ici, la CI GitHub Actions, qui exécute exactement « cmake --build et
ctest » à chaque push et PR.

Implémenter celui-ci en steps qui relanceraient cmake/ctest serait circulaire (ctest
invoquerait ctest) et redondant avec la CI. Son exécution de référence est donc le run CI.

## Chronologie d'implémentation

1. Initialisation git (main, develop, .gitignore).
2. `conanfile.txt` + `conan install` (cache local, binaires précompilés MSVC).
3. CMake racine + squelette `domain/`.
4. Premier test GoogleTest vert (`Document` vide).
5. Premier scénario cwt-cucumber vert (`smoke.feature`).
6. Mesure de couverture locale vérifiée.

### Couverture (fait)

- Outil : OpenCppCoverage 0.9.9 (natif MSVC), installé via winget.
- Cible CMake `coverage` : lance les binaires de test sous OpenCppCoverage, agrège les
  passes (`--input_coverage`), produit `build/coverage/report/index.html` (HTML) et
  `build/coverage/coverage.xml` (Cobertura).
- Filtre `--sources domain` : seuls nos fichiers sont mesurés, les deps sont hors périmètre.
- Cibles du projet compilées avec `/Zi` + `/DEBUG` (PDB) même en Release — sans PDB la
  mesure est vide (piège constaté).

### Convention de cycle (arrêtée à l'A0, valable pour toutes les US)

Pour chaque fonctionnalité, le cycle est BDD-first :

1. Écrire le `.feature` (mots-clés Gherkin en anglais — cwt-cucumber 2.7 ne supporte que
   english/german/spanish —, texte des steps en français) → BDD rouge (steps undefined).
2. Implémenter les steps avec du code lisible (pilotage uniquement, aucune logique) → BDD
   toujours rouge (assertions).
3. Écrire le test unitaire à partir du code des steps, sur l'API métier appelée → TU rouge.
4. Implémenter l'API métier pour passer le TU → TU vert.
5. Rejouer le scénario → BDD vert (la chaîne complète est prouvée).

Cas particulier du smoke test A0 : la classe `Document` existait déjà (conduite par le TU),
le BDD est donc passé directement.

### Notes techniques (cwt-cucumber 2.7)

- Le runner fournit son propre `main()` (`cucumber.lib`) : les binaires de test BDD n'écrivent
  pas de `main`.
- Cible CMake : `cwt-cucumber::cwt-cucumber`, après `find_package(cwt-cucumber CONFIG REQUIRED)`.
- Le dossier des `.feature` est passé en argument du binaire dans `add_test`.
- Gherkin français non supporté : `#language: fr` sans effet, mots-clés anglais obligatoires.

## Critères d'acceptation

- `cmake --build` et les tests passent depuis CLion sur Windows 11. ✅
- Le choix du compilateur (MSVC 2022, toolchain 194) est acté et documenté dans le README. ✅
- La couverture est mesurable localement. ✅ (`cmake --build --preset conan-release --target coverage`)
