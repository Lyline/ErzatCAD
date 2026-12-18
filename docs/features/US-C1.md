# US C1 — Fenêtre principale

## Objectif

Layout arbre à gauche / viewer au centre, fenêtre redimensionnable.

**Pourquoi d'abord** : c'est le conteneur de tout le reste ; sans lui, rien ne peut être testé en GUI.

## Plan d'implémentation

- `app/` : `MainWindow` (QMainWindow), QDockWidget ou QSplitter avec arbre à gauche, viewer B1
  injecté au centre.
- Premier scénario `@gui` : le mécanisme « un scénario, deux couches » (§5.2) est mis en œuvre ici.

## User stories (Gherkin)

```gherkin
Feature: Fenêtre principale
  @gui
  Scenario: Layout initial
    Given l'application est lancée
    Then l'arbre de modèle est visible à gauche
    And le viewer 3D est visible au centre

  Scenario: Redimensionnement
    Given l'application est lancée
    When la fenêtre est redimensionnée
    Then les deux zones restent visibles et proportionnées
```

## Chronologie d'implémentation

1. Squelette `app/` + `MainWindow`.
2. Layout arbre / viewer.
3. Premier binding GUI cwt-cucumber (QtTest pilote les widgets).

## Critères d'acceptation

- La fenêtre s'ouvre, le layout est correct, le redimensionnement fonctionne.
- Le scénario `@gui` passe.
