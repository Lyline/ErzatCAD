# US C2 — Menus fichier

## Objectif

Nouveau, ouvrir / enregistrer STEP, quitter.

**Pourquoi ensuite** : ils ne s'appuient que sur A8 et rien de visuel — premier scénario `@gui` de
bout en bout (créer → exporter).

## Plan d'implémentation

- Menu Fichier branché sur l'API STEP de A8 via le document.
- Actions Qt (`QAction`), raccourcis standards (Ctrl+N, Ctrl+O, Ctrl+S, Ctrl+Q).

## User stories (Gherkin)

```gherkin
Feature: Menus fichier
  @gui
  Scenario: Créer puis exporter
    Given l'application est lancée avec un document vide
    When je crée une boîte et j'enregistre en STEP
    Then le fichier STEP existe et se réimporte avec le même volume

  Scenario: Nouveau document
    Given l'application avec un document non vide
    When je choisis Nouveau
    Then le document est vide
```

## Chronologie d'implémentation

1. Menu Fichier + actions.
2. Branchement sur A8.
3. Scénario `@gui` de bout en bout.

## Critères d'acceptation

- Le cycle créer → exporter → importer fonctionne depuis l'interface.
