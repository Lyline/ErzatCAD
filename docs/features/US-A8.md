# US A8 — Import / export STEP

## Objectif

Import / export STEP avec conservation des noms d'objets. `STEPCAFControl`.

## Plan d'implémentation

- `domain/include/erzatcad/step_io.hpp` : `exportStep(chemin)`, `importStep(chemin)`.
- Document OCCT `XCAFApp_Application` / `TDocStd_Document` pour porter les noms.
- Schéma AP203 vs AP214 : comportement défini et documenté (AP214 par défaut).
- Erreurs jamais silencieuses : chemin non inscriptible, fichier absent/vide/corrompu.

## User stories (Gherkin)

```gherkin
Feature: Import / export STEP
  @metier
  Scenario: Aller-retour export/import
    Given un document de 3 objets nommés
    When j'exporte en STEP puis réimporte
    Then le document contient les mêmes objets
    And les volumes sont identiques à tolérance près
    And les noms sont conservés

  Scenario: Chemin non inscriptible
    Given un chemin non inscriptible
    When j'exporte
    Then une erreur propre est levée

  Scenario: Fichier corrompu
    Given un fichier STEP vide ou corrompu
    When j'importe
    Then une erreur explicite est levée
```

## Chronologie d'implémentation

1. Tests GTest sur l'aller-retour export → import.
2. Implémentation `STEPCAFControl_Writer/Reader` + gestion des erreurs.
3. Cas limites (chemins, fichiers invalides).

## Critères d'acceptation

- Aller-retour export → import sans perte de volume.
- Erreurs jamais silencieuses.
