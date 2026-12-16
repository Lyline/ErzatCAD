# US B1 — Viewer 3D de test

## Objectif

Composant viewer encapsulé (OCCT Visualization) affichant le contenu du document : rotation /
zoom / pan à la souris, couleurs distinctes par objet, sélection à la souris.

## Plan d'implémentation

- Composant isolé `Viewer` encapsulant `AIS_InteractiveContext` / `V3d_Viewer`, injectable dans
  la fenêtre Qt (phase C), sans aucune logique métier.
- Testable headless là où OCCT le permet.
- Couverture 100 % : encapsulation + refactor systématique du code d'affichage (risque §9).

## User stories (Gherkin)

```gherkin
Feature: Viewer 3D
  @metier
  Scenario: Affichage des primitives
    Given un document contenant des primitives
    When le viewer affiche la scène
    Then chaque objet est visible avec une couleur distincte

  Scenario: Document vide
    Given un document vide
    When le viewer affiche la scène
    Then la scène est vide sans erreur

  Scenario: Redimensionnement
    Given le viewer affiché
    When la fenêtre est redimensionnée
    Then le rendu s'adapte sans erreur
```

## Chronologie d'implémentation

1. Composant `Viewer` headless (contexte AIS sans fenêtre).
2. Interactions caméra (rotation / zoom / pan).
3. Sélection à la souris (le plus proche en cas de superposition).

## Critères d'acceptation

- Le viewer est un composant isolé, injectable, testable headless là où OCCT le permet.
- Aucune logique métier dans le viewer.
