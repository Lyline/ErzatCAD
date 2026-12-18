# US A5 — Soustraction

## Objectif

Percements, mortaises, feuillures — **cœur du besoin ébénisterie**. `BRepAlgoAPI_Cut`.

## Plan d'implémentation

- `domain/include/erzatcad/booleans.hpp` : `subtract(idCible, idOutil)`.
- La cible est modifiée ; l'outil est marqué « consommé » (cf. A2).
- Gestion explicite des cas : résultat vide, disjonction, échelles très différentes.

## User stories (Gherkin)

```gherkin
Feature: Soustraction
  @metier
  Scenario: Percement d'une boîte par un cylindre
    Given une boîte et un cylindre traversant
    When je soustrais le cylindre de la boîte
    Then la boîte est percée et son volume a diminué du volume du trou
    And le cylindre est marqué « consommé »

  Scenario: Objets disjoints
    Given deux objets disjoints
    When je soustrais l'un de l'autre
    Then la cible est inchangée (comportement documenté)

  Scenario: Cible incluse dans l'outil
    Given une cible entièrement contenue dans l'outil
    When je soustrais
    Then le résultat est un objet vide, géré explicitement

  Scenario: Échelles très différentes
    Given deux objets d'échelles 1:10000
    When je soustrais
    Then les tolérances OCCT sont respectées et le résultat est valide
```

## Chronologie d'implémentation

1. Tests GTest sur volumes et validité (`BRepCheck_Analyzer`).
2. Implémentation `BRepAlgoAPI_Cut` + gestion des cas limites.
3. Intégration undo/redo (A3) et marquage « consommé » (A2).
4. Scénario `@metier` vert.

## Critères d'acceptation

- `BRepCheck_Analyzer` vert sur tous les cas.
- Volumes validés par GoogleTest ; scénario `@metier` vert.
