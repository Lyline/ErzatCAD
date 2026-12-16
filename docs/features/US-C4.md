# US C4 — Arbre de modèle synchronisé

## Objectif

Arbre ⇄ métier ⇄ viewer : sélection, suppression, renommage synchronisés dans les deux sens,
scénario Gherkin `@gui`.

**Pourquoi ici** : il synchronise ce qui existe déjà (créations de C3, viewer de B1) et doit exister
avant les actions qui modifient la scène.

## Plan d'implémentation

- Modèle Qt (`QAbstractItemModel` ou liste simple) miroir du document.
- Signaux/slots bidirectionnels : sélection arbre ↔ sélection viewer, modifications métier → arbre.

## User stories (Gherkin)

```gherkin
Feature: Arbre de modèle synchronisé
  @gui
  Scenario: Sélection dans l'arbre
    Given le document contient 2 objets
    When je sélectionne le premier dans l'arbre
    Then il est sélectionné dans le viewer

  Scenario: Suppression via l'arbre
    Given un objet sélectionné dans l'arbre
    When je le supprime
    Then il disparaît de l'arbre, du document et du viewer

  Scenario: Renommage dans l'arbre
    Given un objet dans l'arbre
    When je le renomme par double-clic
    Then le document porte le nouveau nom
```

## Chronologie d'implémentation

1. Modèle d'arbre alimenté par le document.
2. Synchronisation bidirectionnelle des sélections.
3. Suppression / renommage synchronisés.

## Critères d'acceptation

- Sélection, suppression et renommage sont cohérents dans les trois vues (arbre, métier, viewer).
