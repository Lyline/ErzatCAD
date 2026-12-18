# ErzatCAD

[![CI](https://github.com/Lyline/ErzatCAD/actions/workflows/ci.yml/badge.svg)](https://github.com/Lyline/ErzatCAD/actions/workflows/ci.yml)

Application de CAO 3D pédagogique en C++20 / OCCT / Qt, préparation au projet Leb-Pro.
Voir [docs/cahier-des-charges.md](docs/cahier-des-charges.md) et les feuilles de route par
fonctionnalité dans [docs/features/](docs/features/).

**Mode de développement** : pair programming avec un assistant IA — le pilote écrit le code,
l'assistant vérifie, aide et relit.

## Environnement de développement (Windows 11)

1. **CLion 2025.3+** — IDE unique du projet.
2. **Visual Studio Build Tools 2022** (toolset v143, compilateur MSVC 19.4x) avec la charge de
   travail « Développement Desktop C++ ». C'est le **compilateur** utilisé par le projet
   (binaires Conan précompilés disponibles pour OCCT et Qt). L'IDE Visual Studio n'est jamais
   utilisé ; CLion s'appuie sur le compilateur via *Settings → Build, Execution, Deployment →
   Toolchains → Visual Studio*.
3. **Python 3** + Conan 2 :
   ```
   pip install conan
   ```

## Première configuration Conan

```
conan profile detect
```

Éditer ensuite le profil `%USERPROFILE%\.conan2\profiles\default` et vérifier ces lignes
(indispensable : `cppstd=20`, requis par cwt-cucumber) :

```
compiler=msvc
compiler.version=194
compiler.cppstd=20
compiler.runtime=dynamic
```

## Build et tests

```
conan install . --build=missing
cmake --preset conan-default
cmake --build --preset conan-release
ctest --preset conan-release --output-on-failure
```

Le premier `conan install` télécharge OCCT, Qt, GoogleTest et cwt-cucumber (plusieurs
centaines de Mo, une seule fois) ; ensuite tout provient du cache local Conan.

Dans CLion : ouvrir le dossier racine, puis dans *Settings → Build, Execution,
Deployment → CMake*, activer le profil de preset `conan-default`. Les tests apparaissent
dans le panneau CTest.

## Couverture de code

Outil : **OpenCppCoverage** (natif MSVC) — `winget install OpenCppCoverage.OpenCppCoverage`.

```
cmake --build --preset conan-release --target coverage
```

La cible `coverage` lance tous les tests sous OpenCppCoverage, agrège les résultats et
produit dans `build/coverage/` :

- `report/index.html` — rapport lisible ;
- `coverage.xml` — format Cobertura (exploitable en CI).

Seule la couverture de `domain/` est mesurée (`--sources domain`) ; les dépendances OCCT/Qt
sont hors périmètre. Les cibles du projet sont compilées avec `/Zi` + `/DEBUG` (PDB) même en
Release pour permettre la mesure. Objectif projet : 100 % de lignes sur `domain` et `app`
(cf. cahier des charges §5.3).

## Intégration continue

GitHub Actions (`.github/workflows/ci.yml`) sur runner Windows (MSVC) : Conan (avec cache),
build, CTest, couverture OpenCppCoverage et **échec du build si le seuil de 100 % de lignes
n'est pas atteint**. Le rapport de couverture est publié en artefact à chaque exécution.

## Arborescence

```
domain/        Couche métier OCCT pure (aucune dépendance Qt)
domain/tests   Tests GoogleTest + scénarios Gherkin (cwt-cucumber)
docs/          Cahier des charges + feuilles de route par fonctionnalité
app/           Application Qt (à partir de la phase C)
```

## Notes de versions

- **OCCT 8.0.1** : dernière version dont la recette Conan Center est publiée. Passage à
  8.0.2 dès publication de la recette (même série 8.0, impact nul sur le code).
- **Qt 6.8.5** (LTS), partagé. Si l'approvisionnement Qt pose problème au premier
  `conan install`, retirer temporairement la ligne `qt/6.8.5` de `conanfile.txt`
  (elle n'est utilisée qu'à partir de la phase C) et la remettre le moment venu.
- Toolkits OCCT liés par la couche domain (noms OCCT 8.0) : `TKernel TKMath TKG2d TKG3d
  TKGeomBase TKBRep TKGeomAlgo TKTopAlgo TKPrim TKBO TKBool TKFillet TKShHealing TKXSBase
  TKDESTEP`.
