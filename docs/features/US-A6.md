# US A6 — Union

## Objectif

Assemblage de solides (plateau/pieds). `BRepAlgoAPI_Fuse`.

## Plan d'implémentation

- `domain/include/erzatcad/booleans.hpp` : `fuse(idA, idB)` → 1 solide résultat, second objet
  marqué « consommé ».
- Commande réversible (A3).

## User stories (Gherkin)

```gherkin
Feature: Union
  @metier
  Scenario: Deux solides disjoints
    Given deux solides disjoints de volumes V1 et V2
    When je les unis
    Then le résultat est 1 solide de volume V1 + V2

  Scenario: Solides chevauchés
    Given deux solides qui se chevauchent
    When je les unis
    Then le résultat est 1 solide de volume correct (intersection comptée une fois)

  Scenario: Union d'un objet avec lui-même
    Given un objet unique
    When je l'unit avec lui-même
    Then le résultat est inchangé
```

## Chronologie d'implémentation

1. Tests GTest (volumes, solidité du résultat).
2. Implémentation `BRepAlgoAPI_Fuse` + cas limites.
3. Intégration undo/redo.

## Critères d'acceptation

- Solidité du résultat, volume validé, undo/redo fonctionnel.
