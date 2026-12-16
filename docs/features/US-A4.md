# US A4 — Transformation d'objet (translation / rotation)

## Objectif

Translation (dx, dy, dz) et rotation (point, direction, angle) d'un objet via `gp_Trsf` appliquée
au placement `TopLoc_Location`, **sans dupliquer la géométrie** — la manière idiomatique OCCT.

## Plan d'implémentation

- `domain/include/erzatcad/transform.hpp` : `translate(id, dx, dy, dz)`,
  `rotate(id, point, direction, angle)` — composition dans le `TopLoc_Location` existant.
- Commandes réversibles (A3) pour chaque transformation.
- Normalisation de l'angle sur 0–2π ; contrôle de dérive numérique sur rotations accumulées.

## User stories (Gherkin)

```gherkin
Feature: Transformation d'objet
  @metier
  Scenario: Translation puis rotation
    Given une boîte placée à l'origine
    When je la translate de (10, 0, 0) puis la rotationne de 90° autour de Z
    Then sa bounding box est correctement déplacée et tournée
    And son volume est inchangé

  Scenario: Objet inexistant
    Given un document quelconque
    When je translate l'objet "Inconnu"
    Then une erreur est levée

  Scenario: Rotation accumulée
    Given un objet
    When j'applique 360 rotations successives de 1°
    Then sa position finale correspond à la position initiale à tolérance près
```

## Chronologie d'implémentation

1. Tests GTest (volume invariant, bounding box, dérive numérique).
2. Implémentation `gp_Trsf` + `TopLoc_Location` sans duplication de géométrie.
3. Commandes undo/redo sur les transformations.

## Critères d'acceptation

- Volume invariant ; bounding box correctement déplacée/tournée.
- Undo/redo fonctionnel sur les transformations.
