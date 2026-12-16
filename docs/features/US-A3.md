# US A3 — Annuler / rétablir (pattern Command)

## Objectif

Chaque opération du document (création, transformation, booléen, fillet, suppression) est une
commande réversible enregistrée dans une pile undo/redo de profondeur illimitée.

**Pourquoi cette position** : le pattern Command doit exister avant la première commande de
soustraction, sinon toutes les US suivantes devraient être réécrites après coup. C'est également
l'architecture des vrais CAD (FreeCAD, etc.).

## Plan d'implémentation

- `domain/include/erzatcad/command.hpp` : interface `Command` (`execute`, `undo`), pile
  `CommandStack` (`push`, `undo`, `redo`, `canUndo`, `canRedo`).
- Adaptation de toutes les opérations A1–A2 en commandes concrètes.
- Purge de la branche redo à chaque nouvelle opération après undo.

## User stories (Gherkin)

```gherkin
Feature: Undo / redo
  @metier
  Scenario: Undo restaure l'état exact
    Given un document contenant une boîte
    When j'annule la création
    Then le document est vide et ne contient aucune trace de la boîte

  Scenario: Redo rejoue l'opération
    Given une création qui vient d'être annulée
    When je rétablis
    Then la boîte est de retour (géométrie, placement, nom)

  Scenario: Undo sur pile vide
    Given une pile de commandes vide
    When j'annule
    Then l'opération est un no-op silencieux

  Scenario: Nouvelle opération après undo
    Given une création annulée
    When je crée un cylindre
    Then la branche redo est purgée
```

## Chronologie d'implémentation

1. Interface `Command` + `CommandStack` testées seules (TDD).
2. Migration des opérations A1–A2 en commandes.
3. Test de rejeu complet : toutes les opérations de A1–A2 via undo/redo sans perte d'état.

## Critères d'acceptation

- Toutes les opérations de A1–A2 rejouées via undo/redo sans perte d'état.
- Couverture 100 %.
