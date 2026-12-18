# US C5 — Undo / redo UI

## Objectif

Menu, boutons et raccourcis Ctrl+Z / Ctrl+Y branchés sur la pile de commandes de A3.

**Pourquoi ici** : le pattern Command existe depuis A3, le câblage est minime — et l'utilisateur ne
peut rien « casser » sans revenir en arrière pendant le reste de la phase C.

## Plan d'implémentation

- Actions Édition → Annuler / Rétablir, boutons barre d'outils, raccourcis.
- Activation/désactivation des actions selon `canUndo` / `canRedo`.

## User stories (Gherkin)

```gherkin
Feature: Undo / redo UI
  @gui
  Scenario: Annuler une création
    Given une boîte créée via l'interface
    When j'appuie sur Ctrl+Z
    Then la boîte disparaît de l'arbre, du document et du viewer

  Scenario: Rétablir
    Given une création annulée
    When j'appuie sur Ctrl+Y
    Then la boîte revient

  Scenario: Actions désactivées
    Given une pile vide
    Then les actions Annuler et Rétablir sont désactivées
```

## Chronologie d'implémentation

1. Actions + raccourcis branchés sur `CommandStack`.
2. Gestion de l'état activé/désactivé.
3. Scénario `@gui`.

## Critères d'acceptation

- Undo/redo complets depuis l'UI, actions reflétant l'état de la pile.
