# US A2 — Gestion du document

## Objectif

Lister, renommer et supprimer les objets du document, avec un ordre stable.

## Plan d'implémentation

- `domain/include/erzatcad/document.hpp` : API `objects()`, `rename(id, nom)`, `remove(id)`.
- Ordre stable : conteneur séquentiel (vector) indexé par identifiant stable.
- Marquage « consommé » pour les objets entrés dans une soustraction (prépare A5).
- Tests : `domain/tests/test_document.cpp` + `features/document.feature` (tag `@metier`).

## User stories (Gherkin)

```gherkin
Feature: Gestion du document
  @metier
  Scenario: Liste dans l'ordre de création
    Given un document contenant 3 objets
    When je liste les objets
    Then ils apparaissent dans l'ordre de création

  Scenario: Renommage
    Given un document contenant un objet "Box_1"
    When je renomme "Box_1" en "Plateau"
    Then le document contient un objet "Plateau"

  Scenario: Suppression d'un objet inexistant
    Given un document quelconque
    When je supprime l'objet "Inconnu"
    Then une erreur est levée et l'état du document est inchangé

  Scenario: Suppression d'un objet consommé
    Given un objet consommé par une soustraction
    When je tente de le supprimer
    Then la suppression est refusée
```

## Chronologie d'implémentation

1. Tests GTest écrits d'abord (liste, renommage, suppressions nominales et limites).
2. Implémentation des invariants (unicité des noms, stabilité de l'ordre).
3. Scénario `@metier` vert.

## Critères d'acceptation

- API `Document` couverte à 100 %.
- Invariants maintenus après chaque opération.
