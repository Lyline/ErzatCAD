# Suivi des User Stories

Tableau de bord du projet — mis à jour à chaque jalon.
Légende : ⬜ à faire · 🟡 en cours · ✅ implémentée et commitée sur sa branche · 🔀 fusionnée dans `develop`

## Phase A — Métier OCCT (sans interface)

| US | Fonctionnalité | État | Branche / PR |
|---|---|---|---|
| A0 | Socle projet (CMake, Conan, tests TU+BDD, couverture, CI) | 🟡 | `feature/A0-socle-projet` — [PR #1](https://github.com/Lyline/ErzatCAD/pull/1) |
| A1 | Création de primitives (boîte, cylindre, sphère) | ⬜ | — |
| A2 | Gestion du document (liste, renommage, suppression) | ⬜ | — |
| A3 | Annuler / rétablir (pattern Command) | ⬜ | — |
| A4 | Transformation d'objet (translation / rotation) | ⬜ | — |
| A5 | Soustraction (`BRepAlgoAPI_Cut`) | ⬜ | — |
| A6 | Union (`BRepAlgoAPI_Fuse`) | ⬜ | — |
| A7 | Fillet sur face | ⬜ | — |
| A8 | Import / export STEP | ⬜ | — |

## Phase B — Visualisation OCCT

| US | Fonctionnalité | État | Branche / PR |
|---|---|---|---|
| B1 | Viewer 3D de test | ⬜ | — |

## Phase C — Intégration Qt

| US | Fonctionnalité | État | Branche / PR |
|---|---|---|---|
| C1 | Fenêtre principale | ⬜ | — |
| C2 | Menus fichier | ⬜ | — |
| C3 | Dialogues de création | ⬜ | — |
| C4 | Arbre de modèle synchronisé | ⬜ | — |
| C5 | Undo / redo UI | ⬜ | — |
| C6 | Actions booléennes / fillet via UI | ⬜ | — |
| C7 | Transformations via UI | ⬜ | — |

## Projet de validation

| US | Fonctionnalité | État | Branche / PR |
|---|---|---|---|
| V1 | Créer une table (E2E) | ⬜ | — |

---

## Reste à faire pour clore A0

- [x] Socle CMake + Conan (cache local, sans retéléchargement)
- [x] TU GoogleTest vert (`Document.NewDocumentIsEmpty`)
- [x] Scénario BDD cwt-cucumber vert (`smoke.feature`)
- [x] Couverture 100 % localement (cible `coverage`, OpenCppCoverage)
- [x] README (environnement, compilateur MSVC documenté)
- [x] CI GitHub Actions verte (build + tests 2/2 + seuil couverture 100 %)
      — OCCT 8.0.1 compilé depuis la source (~1h, pas de binaire Conan Center) ;
      le cache Conan de la CI est désormais warm, runs suivants attendus rapides
- [x] Convention « scénario = critère d'acceptation ou test automatisé » (US-A0.md)
- [ ] Scénario méta `@infra` (socle.feature + cucumber_infra) — en cours, non commité
- [ ] Revue + merge de la PR #1 vers `develop`
