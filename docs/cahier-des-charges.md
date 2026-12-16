# Cahier des charges — ErzatCAD

Application desktop C++ de CAO 3D à vocation **pédagogique** : exercice de découverte d'OCCT
(Open CASCADE Technology) en préparation du projet Leb-Pro. Le développement suit les méthodes
d'entreprise : cahier des charges, user stories avec cas nominaux et limites, plan chronologique,
tests automatisés, revue par pull request.

Projet de validation finale : **modéliser une table en bois** (cf. US V1).

---

## 1. Contexte et objectifs

### 1.1 Contexte

ErzatCAD est une application d'apprentissage. Elle n'a pas d'objectif commercial. Son architecture
et ses choix techniques doivent toutefois refléter les pratiques d'un développement professionnel
(gestion de dépendances, tests, BDD, revue de code, gitflow).

### 1.2 Mode de développement — pair programming

Le développement se fait en **pair programming** avec un assistant IA (Mistral Vibe) :

- **le pilote** (l'auteur du projet) écrit le code ;
- **l'observateur** (l'assistant) vérifie le code écrit, propose des corrections, aide au
  diagnostic des erreurs OCCT/CMake/Conan, rédige et relit les tests.

L'assistant peut également produire du code à la demande du pilote ; dans tous les cas, le pilote
comprend, valide et assume chaque ligne qui entre dans le dépôt.

### 1.3 Objectifs pédagogiques

- Comprendre les concepts OCCT :
  - B-Rep (solides, faces, arêtes), types `TopoDS`, géométrie `gp`
  - Construction de primitives (`BRepPrimAPI`)
  - Opérations booléennes (`BRepAlgoAPI`)
  - Congés / fillets (`BRepFilletAPI`)
  - Transformations et placements (`gp_Trsf`, `TopLoc_Location`)
  - Data exchange STEP (`STEPCAFControl`)
  - Visualisation 3D (OCCT Visualization, AIS)
- Adopter le workflow professionnel : TDD/BDD, couverture de code, gitflow, revue par PR

## 2. Périmètre

### 2.1 Inclus

- Viewer 3D : rotation / zoom / pan à la souris, sélection d'objets et de faces
- Primitives paramétrées : boîte (L, l, h), cylindre (r, h), sphère (r)
- Arbre de modèle : liste des objets, sélection, renommage, suppression
- Transformations : translation et rotation des volumes
- Opérations booléennes : **soustraction (prioritaire)** et union (cas nominal)
- Fillet (congé) sur face sélectionnée
- Import / export STEP
- **Annuler / rétablir** (undo/redo) sur toutes les opérations du document
- Projet de validation : création d'une table (US V1)

### 2.2 Exclus

- Sketcher 2D, contraintes paramétriques
- Assemblages, multi-documents
- Gizmo 3D de manipulation à la souris (les transformations passent par dialogue numérique et
  flèches clavier)
- Export STEP avancé (couleurs, noms d'assemblage, structures AP242)
- Systèmes d'exploitation autres que Windows 11 (cible unique de développement)

## 3. Contraintes techniques

| Élément | Choix |
|---|---|
| Langage | C++20 (baseline OCCT 8.0 = C++17 ; cwt-cucumber exige C++20) |
| OCCT | 8.0.1 via Conan (dernière recette Conan Center publiée ; passage à 8.0.2 dès publication de la recette — même série 8.0) |
| Qt | 6.8.5 LTS (Widgets) |
| Build | CMake ≥ 3.16, Ninja, IDE CLion |
| OS de développement | Windows 11 |
| Compilateur | MSVC 2022 (toolchain 194, via Visual Studio Build Tools 2022 — binaires Conan précompilés OCCT et Qt disponibles ; CLion reste l'IDE unique) |
| Dépendances | Conan 2 — `conanfile.txt` avec versions figées (OCCT, Qt, GoogleTest, cwt-cucumber) |
| Tests unitaires | GoogleTest |
| Tests BDD | cwt-cucumber (Gherkin) — <https://those1990.github.io/cwt-cucumber/> |
| Couverture | 100 % de lignes sur toutes les cibles applicatives (gcovr), cf. § 5 |
| Gestion de versions | Gitflow simplifié, cf. § 6 |

## 4. Architecture cible

Trois couches à dépendances unidirectionnelles descendantes. C'est cette séparation qui permet
d'exécuter **le même scénario Gherkin** contre la couche métier et contre l'interface.

```
┌──────────────────────────────────────────────────────────┐
│  app/      Application Qt : fenêtre, arbre, dialogues,   │
│            câblage signaux/slots, actions                │
├──────────────────────────────────────────────────────────┤
│  domain/   Métier OCCT pur : Document, primitives,       │
│            transformations, booléens, fillet, STEP I/O,  │
│            pile de commandes (undo/redo)                 │
│            → aucune dépendance Qt                        │
├──────────────────────────────────────────────────────────┤
│  OCCT 8.0.2 (kernel, modeling, dataexchange, visualization) │
└──────────────────────────────────────────────────────────┘
```

Règles :

- `domain` expose une API complète testable sans UI. Aucune classe de `domain` n'inclut d'en-tête Qt.
- `app` n'appelle que `domain`. Le viewer 3D (OCCT Visualization) est encapsulé dans un composant
  dédié, injecté dans la fenêtre Qt.
- Toute opération modifiant le document passe par le pattern Command (cf. US A3).

## 5. Politique de tests

### 5.1 Pyramide des tests

1. **Tests unitaires** (base, rapides, nombreux) — GoogleTest sur `domain` :
   chaque opérateur OCCT isolé, cas limites géométriques (paramètres nuls/négatifs, formes
   dégénérées, échelles extrêmes).
2. **Tests BDD intégration métier** (milieu) — cwt-cucumber : scénarios Gherkin des US métier,
   exécutés contre `domain` seul.
3. **Tests BDD GUI** (milieu) — **les mêmes fichiers `.feature`**, rejoués avec les bindings GUI
   (QtTest pilote les widgets), sélectionnés par tag `@gui`.
4. **Tests E2E smoke** (sommet, peu nombreux) — lancement de l'application, création d'une boîte,
   export STEP de bout en bout.

### 5.2 Mécanisme « un scénario, deux couches »

Un scénario Gherkin est agnostique de la couche : ce sont les step definitions qui décident quoi
appeler. Mise en place :

- Un fichier `.feature` unique par US.
- Deux contextes de step definitions : un qui pilote `domain`, un qui pilote l'application GUI.
- Des hooks tagués (`BEFORE_T` / `AFTER_T` de cwt-cucumber) activent le contexte selon le tag du
  scénario (`@metier` ou `@gui`).
- Exécution : le même scénario est joué deux fois, une fois par couche, avec le même langage
  d'acceptation.

### 5.3 Couverture de code

- Outil : gcovr (GCC/Clang) ou équivalent natif MSVC, seuil **100 % de lignes** sur `domain` et `app`.
- Règle : toute ligne prouvée non testable est **refactorée** pour devenir testable (extraction de
  classe, injection), jamais exclue du périmètre de mesure.
- `main()` reste volontairement trivial.
- La mesure de couverture est vérifiée localement à chaque PR avant validation.

## 6. Gestion de versions — gitflow simplifié

| Branche | Rôle |
|---|---|
| `main` | État validé, tags de jalons (v0.1 fin phase A, etc.) |
| `develop` | Intégration continue des US — **les pull requests y aboutissent** |
| `feature/A1-primitives`, … | Une branche par US, PR vers `develop` |

Pas de branches `release/*` ni `hotfix/*` (pas de production ni de releases à geler). Chaque US
fait l'objet d'une pull request revue et validée avant merge dans `develop`.

## 7. Plan chronologique

```
A0 → A1 → A2 → A3 → A4 → A5 → A6 → A7 → A8 → B1 → C1 → C2 → C3 → C4 → C5 → C6 → C7 → V1
```

## 8. User Stories

**Organisation par fonctionnalité.** Chaque fonctionnalité (US) fait l'objet d'un fichier dédié
`docs/features/US-<id>.md` (ex. `docs/features/US-A1.md`) contenant :

1. l'objectif de la fonctionnalité ;
2. le plan d'implémentation (fichiers, classes, APIs) ;
3. les user stories rédigées en Gherkin (nominal + limites) ;
4. la chronologie d'implémentation (étapes ordonnées, TDD) ;
5. les critères d'acceptation.

Le présent document reste la référence d'ensemble ; le fichier par US est la feuille de route
d'exécution, mise à jour au fil de l'implémentation.

Convention : chaque US est rédigée en Gherkin (Given/When/Then) au début de son implémentation ;
le même scénario est exécuté sur `@metier` puis sur `@gui` quand l'US a une interface.

### Phase A — Métier OCCT (sans interface)

#### A0 — Socle projet

Mise en place de l'infrastructure : dépôt gitflow (`main` + `develop`), CMake + CLion + Ninja,
Conan 2 (OCCT 8.0.2, Qt 6, GoogleTest, cwt-cucumber), squelette `domain/`, premier test vert,
exécution locale build + tests + couverture.

*Critères d'acceptation* : `cmake --build` et les tests passent depuis CLion sur Windows 11 ;
le choix du compilateur (MSVC recommandé) est acté et documenté dans le README.

#### A1 — Création de primitives

Créer une boîte (L, l, h), un cylindre (r, h), une sphère (r) avec paramètres fournis.

- *Nominal* : la primitive est créée, ajoutée au document, nom unique auto-attribué.
- *Limites* : paramètre ≤ 0 → rejet avec erreur explicite ; valeurs extrêmes (10⁶ / 10⁻⁶) →
  acceptées, comportement documenté.
- *Critères* : chaque primitive est un `TopoDS_Solid` valide (`BRepCheck_Analyzer`) ; volume
  correct à tolérance près ; tests GoogleTest + scénario `@metier` verts.

#### A2 — Gestion du document

Lister, renommer, supprimer les objets du document, ordre stable.

- *Nominal* : liste conforme à l'ordre de création ; renommage effectif ; suppression effective.
- *Limites* : suppression d'un objet inexistant → erreur ; suppression d'un objet consommé par une
  soustraction → refus, objet marqué « consommé ».
- *Critères* : API `Document` couverte à 100 % ; invariants maintenus après chaque opération.

#### A3 — Annuler / rétablir (pattern Command)

Chaque opération du document (création, transformation, booléen, fillet, suppression) est une
**commande réversible** enregistrée dans une pile undo/redo de profondeur illimitée.

*Pourquoi cette position* : le pattern Command doit exister avant la première commande de
soustraction, sinon toutes les US suivantes devraient être réécrites après coup. C'est également
l'architecture des vrais CAD (FreeCAD, etc.).

- *Nominal* : undo annule la dernière opération et restaure l'état exact ; redo la rejoue.
- *Limites* : undo/redo sur pile vide → no-op silencieux ; nouvelle opération après undo → purge
  de la branche redo ; undo d'une suppression → l'objet revient exactement (géométrie, placement,
  nom).
- *Critères* : toutes les opérations de A1–A2 rejouées via undo/redo sans perte d'état ;
  couverture 100 %.

#### A4 — Transformation d'objet (translation / rotation)

Translation (dx, dy, dz) et rotation (point, direction, angle) d'un objet via `gp_Trsf` appliquée
au placement `TopLoc_Location`, **sans dupliquer la géométrie** — la manière idiomatique OCCT.

- *Nominal* : translation puis rotation successives ; composition correcte.
- *Limites* : objet inexistant → erreur ; angle normalisé 0–2π ; rotations accumulées → contrôle
  de dérive numérique (tolérance).
- *Critères* : volume invariant ; bounding box correctement déplacée/tournée ; undo/redo
  fonctionnel sur les transformations.

#### A5 — Soustraction

Percements, mortaises, feuillures — **cœur du besoin ébénisterie**. `BRepAlgoAPI_Cut`.

- *Nominal* : boîte − cylindre → trou net ; volumes cibles et outils quelconques.
- *Limites* : objets disjoints → cible inchangée (comportement documenté) ; cible ⊂ outil → objet
  vide, gestion explicite ; échelles très différentes (1:10⁴) → tolérances OCCT respectées.
- *Critères* : `BRepCheck_Analyzer` vert ; volumes validés par GoogleTest ; scénario `@metier` vert.

#### A6 — Union

Assemblage de solides (plateau/pieds). `BRepAlgoAPI_Fuse`.

- *Nominal* : deux solides disjoints → 1 solide, volume = somme ; solides chevauchés → 1 solide,
  volume correct ; union d'un objet avec lui-même → inchangé.
- *Critères* : solidité du résultat, volume validé, undo/redo fonctionnel.

#### A7 — Fillet sur face

Congé sur les arêtes d'une face sélectionnée. `BRepFilletAPI_MakeFillet`. La sélection de face
est un index dans l'API métier ; l'interaction souris vient en phase C.

- *Nominal* : fillet d'arête de boîte avec rayon valide.
- *Limites* : rayon ≥ demi-épaisseur → échec OCCT remonté en erreur métier propre (aucun crash) ;
  face inexistante → erreur ; rayon ≤ 0 → rejet.
- *Critères* : échecs propres via exceptions métier ; aucun crash sur les cas limites ;
  undo/redo fonctionnel.

#### A8 — Import / export STEP

`STEPCAFControl` pour conserver les noms d'objets.

- *Nominal* : export d'un document de 1..n objets → fichier STEP valide ; ré-import → mêmes
  objets, volumes identiques à tolérance près, noms conservés.
- *Limites* : chemin non inscriptible → erreur propre ; fichier absent/vide/corrompu → erreur
  explicite ; schéma AP203 vs AP214 → comportement défini.
- *Critères* : aller-retour export → import sans perte de volume ; erreurs jamais silencieuses.

### Phase B — Visualisation OCCT

#### B1 — Viewer 3D de test

Composant viewer encapsulé (OCCT Visualization) affichant le contenu du document : rotation /
zoom / pan à la souris, couleurs distinctes par objet, sélection à la souris.

- *Nominal* : primitives affichées ; sélection d'un objet ; interactions caméra fluides.
- *Limites* : document vide → scène vide sans erreur ; redimensionnement de fenêtre ; objets
  superposés → le plus proche est sélectionné.
- *Critères* : le viewer est un composant isolé, injectable, testable headless là où OCCT le
  permet ; aucune logique métier dans le viewer.

### Phase C — Intégration Qt

#### C1 — Fenêtre principale

Layout arbre à gauche / viewer au centre, fenêtre redimensionnable.

*Pourquoi d'abord* : c'est le conteneur de tout le reste ; sans lui, rien ne peut être testé en GUI.

#### C2 — Menus fichier

Nouveau, ouvrir / enregistrer STEP, quitter.

*Pourquoi ensuite* : ils ne s'appuient que sur A8 et rien de visuel — premier scénario `@gui`
de bout en bout (créer → exporter).

#### C3 — Dialogues de création

Dialogues boîte / cylindre / sphère, validation des champs, messages d'erreur des cas limites
de A1.

#### C4 — Arbre de modèle synchronisé

Arbre ⇄ métier ⇄ viewer : sélection, suppression, renommage synchronisés dans les deux sens,
scénario Gherkin `@gui`.

*Pourquoi ici* : il synchronise ce qui existe déjà (créations de C3, viewer de B1) et doit exister
avant les actions qui modifient la scène.

#### C5 — Undo / redo UI

Menu, boutons et raccourcis Ctrl+Z / Ctrl+Y branchés sur la pile de commandes de A3.

*Pourquoi ici* : le pattern Command existe depuis A3, le câblage est minime — et l'utilisateur ne
peut rien « casser » sans revenir en arrière pendant le reste de la phase C.

#### C6 — Actions booléennes / fillet via UI

Sélection de 2 objets → soustraction / union ; sélection de face → fillet, avec messages d'erreur
des cas limites de A5–A7.

*Pourquoi tard* : dépend de la sélection dans l'arbre (C4) et des objets créés (C3) ; c'est la
première US qui enchaîne plusieurs sélections.

#### C7 — Transformations via UI

Déplacement / rotation des objets par dialogue numérique + flèches clavier (gizmo 3D hors
périmètre).

*Pourquoi en dernier* : dépend de la sélection (C4), du rendu du résultat (viewer) et du
undo/redo (C5) ; c'est l'aboutissement avant V1.

#### V1 — Projet de validation : créer une table

Definition of done globale de l'application, exécutée manuellement et couverte par un scénario
Gherkin E2E :

1. Créer 4 pieds (boîtes ou cylindres), les positionner par transformations (A4)
2. Créer le plateau
3. Percer / feuilleter par soustractions (A5)
4. Assemblage par union optionnel (A6)
5. Export STEP (A8)

*Critères d'acceptation* : la table est visible dans le viewer ; le STEP exporté se réimporte avec
les volumes attendus ; tout le chemin undo/redo se rejoue sans erreur ; la couverture reste à
100 %.

## 9. Risques

| Risque | Mitigation |
|---|---|
| Package Conan Qt 6 : build long si pas de binaire précompilé pour la plateforme | Testé dès A0 ; fallback : Qt installé localement (décision à revalider le cas échéant) |
| Couverture 100 % sur le code d'affichage OCCT (phase B) | Encapsulation du viewer, tests headless, refactoring systématique |
| Sélection de faces pour le fillet (complexité OCCT) | Sélection par index côté API métier (A7) ; l'interaction souris n'arrive qu'en C6 |
| cwt-cucumber : projet maintenu par une seule personne | Versions figées dans `conanfile.txt` ; coût de remplacement faible vu la taille du projet |
| Compilateur Windows non défini au moment du cadrage | Décidé en A0 : MSVC 2022 (toolchain 194) pour bénéficier des binaires Conan précompilés OCCT/Qt ; VS 2026 Build Tools installé mais non utilisé par ce projet |

## 10. Références

- Documentation OCCT (overview) : <https://dev.opencascade.org/doc/overview/html/>
- Modélisation (primitives, booléens, fillets) : <https://dev.opencascade.org/doc/overview/html/occt_modalg.html>
- Data exchange (STEP) : <https://dev.opencascade.org/doc/overview/html/occt_data_exchange.html>
- Visualisation : <https://dev.opencascade.org/doc/overview/html/occt_visu.html>
- Guide de migration OCCT 8.0 : <https://dev.opencascade.org/doc/overview/html/occt__upgrade.html>
- Releases OCCT : <https://github.com/Open-Cascade-SAS/OCCT/releases>
- cwt-cucumber (docs) : <https://those1990.github.io/cwt-cucumber/>
- cwt-cucumber (dépôt) : <https://github.com/ThoSe1990/cwt-cucumber>
