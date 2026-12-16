# US C7 — Transformations via UI

## Objectif

Déplacement / rotation des objets par dialogue numérique + flèches clavier (gizmo 3D hors
périmètre).

**Pourquoi en dernier** : dépend de la sélection (C4), du rendu du résultat (viewer) et du
undo/redo (C5) ; c'est l'aboutissement avant V1.

## Plan d'implémentation

- Dialogue numérique (translation dx, dy, dz / rotation point, direction, angle) branché sur A4.
- Flèches clavier : pas de translation incrémentale sur l'objet sélectionné.
- Chaque saisie passe par les commandes A3 (undo/redo immédiat).

## User stories (Gherkin)

```gherkin
Feature: Transformations via UI
  @gui
  Scenario: Déplacement par dialogue
    Given un objet sélectionné
    When je saisis une translation (10, 0, 0) et valide
    Then l'objet est déplacé dans le viewer et dans le document

  Scenario: Déplacement au clavier
    Given un objet sélectionné
    When j'appuie sur la flèche droite
    Then l'objet est déplacé du pas incrémental défini

  Scenario: Rotation par dialogue
    Given un objet sélectionné
    When je saisis une rotation de 90° autour de Z
    Then l'objet est tourné et son volume est inchangé
```

## Chronologie d'implémentation

1. Dialogue numérique de transformation.
2. Flèches clavier (pas incrémental).
3. Undo/redo vérifié sur toutes les saisies.

## Critères d'acceptation

- Déplacement et rotation opérationnels par dialogue et clavier, avec undo/redo.
