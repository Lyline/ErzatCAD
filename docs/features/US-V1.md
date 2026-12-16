# US V1 — Projet de validation : créer une table

## Objectif

Definition of done globale de l'application, exécutée manuellement et couverte par un scénario
Gherkin E2E.

## Plan d'implémentation

Aucun nouveau code de fonctionnalité : enchaînement des US existantes, scénario E2E de bout en
bout, vérification finale de la couverture.

## Scénario E2E (Gherkin)

```gherkin
Feature: Table en bois — projet de validation
  @gui
  Scenario: Créer une table complète
    Given l'application est lancée avec un document vide
    When je crée 4 pieds et les positionne par transformations
    And je crée le plateau
    And je perce / feuillette le plateau par soustractions
    And j'assemble optionnellement par union
    Then la table est visible dans le viewer
    And le STEP exporté se réimporte avec les volumes attendus
    And tout le chemin undo/redo se rejoue sans erreur
```

## Chronologie de validation

1. Créer 4 pieds (boîtes ou cylindres), les positionner par transformations (A4).
2. Créer le plateau.
3. Percer / feuilleter par soustractions (A5).
4. Assemblage par union optionnel (A6).
5. Export STEP (A8).
6. Rejeu complet du chemin undo/redo.
7. Vérification finale de couverture 100 %.

## Critères d'acceptation

- La table est visible dans le viewer.
- Le STEP exporté se réimporte avec les volumes attendus.
- Tout le chemin undo/redo se rejoue sans erreur.
- La couverture reste à 100 %.
