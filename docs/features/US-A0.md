# US A0 — Socle projet

## Objectif

Mettre en place l'infrastructure de développement complète avant toute fonctionnalité métier :
dépôt gitflow, build CMake, dépendances Conan, squelette `domain/`, premier test vert, exécution
locale build + tests + couverture.

## Plan d'implémentation

- Dépôt : `main` + `develop`, branche `feature/A0-socle-projet`.
- `CMakeLists.txt` racine (C++20, Ninja, presets Conan).
- `conanfile.txt` : OCCT 8.0.1 (→ 8.0.2 dès recette publiée), Qt 6.8.5, GoogleTest, cwt-cucumber,
  versions figées.
- `domain/` : bibliothèque `erzatcad_domain`, aucune dépendance Qt.
- `domain/tests/` : cibles GoogleTest et cwt-cucumber enregistrées dans CTest.
- Couverture : gcovr (GCC/Clang) ou équivalent natif MSVC, seuil 100 % lignes sur `domain`.

## User stories (Gherkin)

```gherkin
Feature: Socle projet

  Scenario: Le socle se construit et se teste
    Given le dépôt est configuré avec main et develop
    When j'exécute cmake --build et ctest
    Then la compilation réussit sans erreur
    And tous les tests CTest passent
```

## Chronologie d'implémentation

1. Initialisation git (main, develop, .gitignore).
2. `conanfile.txt` + `conan install` (cache local, binaires précompilés MSVC).
3. CMake racine + squelette `domain/`.
4. Premier test GoogleTest vert (`Document` vide).
5. Premier scénario cwt-cucumber vert (`smoke.feature`).
6. Mesure de couverture locale vérifiée.

## Critères d'acceptation

- `cmake --build` et les tests passent depuis CLion sur Windows 11.
- Le choix du compilateur (MSVC 2022, toolchain 194) est acté et documenté dans le README.
- La couverture est mesurable localement.
