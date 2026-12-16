# US A7 — Fillet sur face

## Objectif

Congé sur les arêtes d'une face sélectionnée. `BRepFilletAPI_MakeFillet`. La sélection de face est
un index dans l'API métier ; l'interaction souris vient en phase C.

## Plan d'implémentation

- `domain/include/erzatcad/fillet.hpp` : `filletFace(id, indexFace, rayon)`.
- Enumération stable des faces d'un solide (index → liste d'arêtes).
- Échecs OCCT remontés en exceptions métier propres, jamais en crash.

## User stories (Gherkin)

```gherkin
Feature: Fillet sur face
  @metier
  Scenario: Fillet nominal
    Given une boîte
    When j'applique un fillet de rayon 1 sur la face 0
    Then le solide résultant est valide et son volume a diminué

  Scenario: Rayon trop grand
    Given une boîte d'épaisseur 2
    When j'applique un fillet de rayon 1.5
    Then une erreur métier propre est levée (échec OCCT remonté, aucun crash)

  Scenario: Rayon négatif
    Given un solide quelconque
    When j'applique un fillet de rayon -0.5
    Then le paramètre est rejeté avec une erreur explicite

  Scenario: Face inexistante
    Given un solide
    When j'applique un fillet sur la face 42
    Then une erreur est levée
```

## Chronologie d'implémentation

1. Tests GTest sur tous les cas limites (aucun crash attendu).
2. Implémentation `BRepFilletAPI_MakeFillet` + exceptions métier.
3. Intégration undo/redo.

## Critères d'acceptation

- Échecs propres via exceptions métier ; aucun crash sur les cas limites.
- Undo/redo fonctionnel.
