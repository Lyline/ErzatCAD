# US C6 — Actions booléennes / fillet via UI

## Objectif

Sélection de 2 objets → soustraction / union ; sélection de face → fillet, avec messages d'erreur
des cas limites de A5–A7.

**Pourquoi tard** : dépend de la sélection dans l'arbre (C4) et des objets créés (C3) ; c'est la
première US qui enchaîne plusieurs sélections.

## Plan d'implémentation

- Ordonner la sélection (cible / outil) : ordre de sélection dans l'arbre ou dialogue de
  confirmation.
- Sélection de face dans le viewer → index de face → API métier A7.
- Messages d'erreur des cas limites A5–A7 affichés proprement.

## User stories (Gherkin)

```gherkin
Feature: Booléens et fillet via UI
  @gui
  Scenario: Percement via interface
    Given une boîte et un cylindre sélectionnés dans cet ordre
    When je lance la soustraction
    Then la boîte est percée et le cylindre est marqué consommé

  Scenario: Fillet sur face sélectionnée
    Given une face de boîte sélectionnée dans le viewer
    When j'applique un fillet de rayon 1
    Then le congé est visible et le solide reste valide

  Scenario: Erreur métier affichée
    Given un fillet de rayon trop grand demandé
    When je valide
    Then un message d'erreur explicite est affiché, aucun crash
```

## Chronologie d'implémentation

1. Ordonnancement des sélections pour les booléens.
2. Sélection de face → fillet.
3. Affichage des erreurs métier.

## Critères d'acceptation

- Soustraction, union et fillet réalisables depuis l'UI ; erreurs propres sur les cas limites.
