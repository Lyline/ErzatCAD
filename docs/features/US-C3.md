# US C3 — Dialogues de création

## Objectif

Dialogues boîte / cylindre / sphère, validation des champs, messages d'erreur des cas limites de A1.

## Plan d'implémentation

- `app/` : dialogues modaux de création, validation côté UI + erreurs métier de A1 affichées
  proprement (jamais de crash sur un champ invalide).

## User stories (Gherkin)

```gherkin
Feature: Dialogues de création
  @gui
  Scenario: Création d'une boîte via dialogue
    Given le dialogue boîte est ouvert
    When je saisis 10, 20, 5 et valide
    Then une boîte apparaît dans le document et le viewer

  Scenario: Champ invalide
    Given le dialogue sphère est ouvert
    When je saisis un rayon négatif et valide
    Then un message d'erreur explicite est affiché et rien n'est créé
```

## Chronologie d'implémentation

1. Dialogues boîte / cylindre / sphère.
2. Validation des champs + affichage des erreurs métier.
3. Scénario `@gui`.

## Critères d'acceptation

- Les trois dialogues créent les primitives ; les cas limites de A1 affichent des erreurs claires.
