# US A1 — Création de primitives

## Objectif

Créer une boîte (L, l, h), un cylindre (r, h) et une sphère (r) avec paramètres fournis, ajoutées
au document avec un nom unique auto-attribué.

## Plan d'implémentation

- `domain/include/erzatcad/primitives.hpp` : API `createBox(L, l, h)`, `createCylinder(r, h)`,
  `createSphere(r)` retournant des `TopoDS_Solid`.
- Validation des paramètres (≤ 0 → exception métier) avant tout appel OCCT.
- Intégration à `Document` : ajout d'objets, nom unique auto-attribué (`Box_1`, `Cylinder_2`, …).
- Tests : `domain/tests/test_primitives.cpp` + `features/primitives.feature` (tag `@metier`).

## User stories (Gherkin)

```gherkin
Feature: Création de primitives
  @metier
  Scenario: Création d'une boîte
    Given un document vide
    When je crée une boîte de dimensions 10 x 20 x 5
    Then le document contient 1 objet nommé "Box_1"
    And l'objet est un solide valide de volume 1000

  Scenario: Paramètre négatif rejeté
    Given un document vide
    When je crée une sphère de rayon -1
    Then une erreur explicite est levée
    And le document contient 0 objet

  Scenario: Valeurs extrêmes acceptées
    Given un document vide
    When je crée une boîte de dimensions 1000000 x 0.000001 x 1
    Then la boîte est créée et le comportement est conforme à la documentation
```

## Chronologie d'implémentation

1. Tests GTest écrits d'abord (TDD) : volume nominal, cas ≤ 0, cas extrêmes.
2. Implémentation `BRepPrimAPI_MakeBox/MakeCylinder/MakeSphere` + validation.
3. Vérification `BRepCheck_Analyzer` + volume via `BRepGProp`.
4. Scénario `@metier` vert.

## Critères d'acceptation

- Chaque primitive est un `TopoDS_Solid` valide (`BRepCheck_Analyzer`).
- Volume correct à tolérance près.
- Tests GoogleTest + scénario `@metier` verts.
