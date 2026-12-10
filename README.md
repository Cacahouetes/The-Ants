# 🐜 The Ants

**Projet Maths en Jeans — MP2I · Sujet 4 : Les fourmis**

> **Problématique :** comment des individus qui ne possèdent qu'une information
> locale peuvent-ils collectivement résoudre un problème global ?

Une colonie de fourmis finit souvent par trouver un chemin court entre la
fourmilière et une source de nourriture, alors qu'aucune fourmi ne connaît la
carte complète. Chaque fourmi dépose des **phéromones** sur son passage, les
suivantes préfèrent les chemins les plus marqués, et les traces s'**évaporent**.
La forêt est modélisée par un **graphe** : sommets = lieux, arêtes = chemins.

Le projet a deux volets indissociables :

- **Théorie** — construire *notre propre* modèle mathématique (choix, dépôt,
  évaporation), l'étudier (suites, points fixes, convergence) et le raffiner.
- **Simulation** — un noyau en **C** sans dépendance graphique, et une interface
  **Raylib** temps réel pour observer, tester et illustrer le modèle.

## Notre démarche : un modèle à nous

On ne plaque pas un algorithme existant sur le problème. On part d'hypothèses
minimales que l'on formule nous-mêmes, puis on les enrichit **un paramètre à la
fois**, chaque ajout étant motivé par une preuve ou une observation :

1. **Hypothèses v1** — réseau à deux chemins, règles les plus simples possibles.
2. **Étude** — équations d'évolution des phéromones, points fixes, limite,
   vitesse de convergence, rôle de l'évaporation. On écrit nos *prédictions
   avant* de simuler.
3. **Confrontation** — simulation vs théorie : chaque écart doit s'expliquer.
4. **Raffinement** — chaque faiblesse observée (convergence lente, piège local,
   oubli trop rapide…) motive une nouvelle hypothèse → un nouveau paramètre →
   retour à l'étude.
5. **Exploitation** — le modèle final devient un algorithme d'optimisation
   (question 6 du sujet).

Le modèle vit dans `docs/modele.md`, les décisions datées dans `docs/journal.md`.
Les formules ne sont volontairement **pas figées dans ce README** : elles
évoluent avec nos résultats.

### Questions à trancher pour la v1 (atelier modèle)

- Quand une fourmi dépose-t-elle : à l'aller, au retour, en continu ?
- Quelle quantité : constante, ou liée à la longueur du trajet ?
- Évaporation : à chaque pas de temps ? proportionnelle à la quantité présente ?
- Choix d'une arête : seulement la phéromone ? une part d'aléatoire ? la
  longueur locale ?
- Mémoire : une fourmi peut-elle repasser par où elle vient ? faire des boucles ?
- Phéromone initiale, bornes éventuelles ?

## Vision cible : l'application

Une fenêtre Raylib, trois zones synchronisées en temps réel :

```
┌────────────────────────────────────┬──────────────────┐
│                                    │   Paramètres     │
│   Vue graphe + fourmis             │   (sliders)      │
│   épaisseur / couleur des arêtes   │                  │
│   selon la phéromone τ             ├──────────────────┤
│                                    │   Contrôles      │
├────────────────────────────────────┤   play / pause   │
│   Courbes τ(t) en direct           │   pas-à-pas      │
│   + longueur trouvée vs optimale   │   reset / seed   │
└────────────────────────────────────┴──────────────────┘
```

- **Vue graphe** : fourmis animées, fourmilière et nourriture identifiables,
  arêtes d'autant plus marquées qu'elles portent de la phéromone, plus court
  chemin (Dijkstra) affichable en surimpression.
- **Panneau de paramètres** : tous les réglages du modèle modifiables à chaud,
  presets de graphes.
- **Courbes** : évolution des phéromones par chemin en direct, indicateurs
  (longueur du chemin emprunté, longueur optimale, fraction de la colonie sur
  le bon chemin).
- **Headless** : le même noyau tourne sans interface et exporte des **CSV**
  pour les figures du rapport.

### Paramètres visés (liste évolutive)

Chaque paramètre n'entre dans le modèle qu'avec une justification écrite dans
`docs/modele.md`.

| Famille    | Paramètres envisagés                                          |
|------------|---------------------------------------------------------------|
| Colonie    | nombre de fourmis, vitesse de déplacement                     |
| Choix      | poids de la phéromone, part d'exploration, biais vers le court |
| Dépôt      | quantité déposée, mode (constant / lié à la longueur)         |
| Évaporation| taux, forme de la décroissance                                |
| Graphe     | topologie, longueurs, phéromone initiale, bornes min/max      |
| Simulation | graine aléatoire, pas de temps, vitesse                       |

## Questions du sujet → phases

| # | Question                                                            | Phases   |
|---|---------------------------------------------------------------------|----------|
| 1 | Si deux chemins existent, lequel est finalement privilégié ?        | 2, 3, 5  |
| 2 | Comment évolue la quantité de phéromone au cours du temps ?         | 2, 3, 5  |
| 3 | Trouve-t-on toujours le chemin le plus court ?                      | 3, 5     |
| 4 | Que se passe-t-il avec l'évaporation (oubli progressif) ?           | 2, 3, 5  |
| 5 | Quelle stratégie trouve rapidement un chemin efficace ?             | 5        |
| 6 | Peut-on construire un algorithme d'optimisation inspiré des fourmis ? | 5      |

## État des lieux

Déjà en place : fenêtre Raylib redimensionnable avec rendu à l'échelle,
génération de nœuds et de liens aléatoires, sélection et déplacement des nœuds
à la souris, Makefile qui compile chez tout le monde.

Pas encore : arêtes avec longueur et phéromone, fourmis, Dijkstra, séparation
noyau / rendu, `.gitignore`.

## Roadmap

### Phase 0 — Assainissement & socle *(en cours)*
- [ ] `.gitignore` + retirer le binaire `main` et les `.o` du suivi git
- [ ] Séparer noyau et rendu : `graph.h` ne doit plus inclure `raylib.h`,
      `RenderNode` part dans le rendu
- [ ] Nettoyer `base.*` (struct `Player` inutilisée) et les variables globales
- [ ] Makefile : cibles `test` et `debug` (sanitizers) en plus de `all/run/clean`
- [ ] GitHub : protéger `main` (PR obligatoire), créer labels et milestones
- [ ] Créer les issues de lancement (liste dans `docs/conventions.md`)
- [ ] `docs/conventions.md` lu et validé par toute l'équipe

### Phase 1 — Graphes
- [ ] Vraies **arêtes** : struct dédiée (extrémités, longueur, phéromone τ) —
      aujourd'hui il n'y a que des voisinages
- [ ] API graphe pure : création, ajout, lecture, sauvegarde / chargement
- [ ] Générateurs : réseau à deux chemins, grille, aléatoire pondéré
- [ ] **Dijkstra** + tests sur graphes connus (référence du vrai plus court chemin)
- [ ] Éditeur souris : déplacement des nœuds (déjà là), ajout / suppression de
      nœuds et d'arêtes

### Phase 2 — Modèle v1 *(en parallèle de la phase 1)*
- [ ] Atelier modèle : trancher les hypothèses (voir plus haut), les écrire
      dans `docs/modele.md`
- [ ] Réseau à deux chemins L₁ < L₂ : règle de choix + équations d'évolution
      de τ₁(t) et τ₂(t)
- [ ] Points fixes, limite, vitesse de convergence ; effet de l'évaporation
- [ ] **Prédictions écrites avant la simulation**, pour une confrontation honnête

### Phase 3 — Fourmis & noyau de simulation
- [ ] Fourmi : déplacement, choix d'arête, dépôt ; colonie de N fourmis
- [ ] Boucle de simulation à pas discret, **déterministe à graine fixée**
- [ ] Évaporation globale à chaque pas
- [ ] Export CSV (τ par arête, longueur trouvée…) + mode headless
- [ ] Confrontation avec les prédictions de la phase 2, écarts expliqués dans
      `docs/journal.md`

### Phase 4 — Interface temps réel
- [ ] Trois zones : vue graphe + fourmis, panneau de paramètres, courbes τ(t)
- [ ] Contrôles : play / pause, pas-à-pas, reset, vitesse, seed, presets
- [ ] Paramètres modifiables à chaud, historique des courbes (buffer circulaire)
- [ ] Surimpression du plus court chemin Dijkstra

### Phase 5 — Exploitation du modèle
- [ ] Enrichissements motivés : un paramètre à la fois, étude théorique + mesures
- [ ] Influence de chaque paramètre (protocole : N runs par réglage, graines
      contrôlées)
- [ ] Optimalité : contre-exemples, conditions de succès
- [ ] Comparaison : recherche purement aléatoire, Dijkstra, notre colonie
- [ ] Version « algorithme d'optimisation » (question 6)

### Phase 6 — Rapport & soutenance
- [ ] Rapport dans `docs/rapport/`, figures issues des CSV
- [ ] Préparation de la présentation Maths en Jeans

Les phases **1 et 2 avancent en parallèle** : le graphe ne dépend pas du modèle,
la théorie ne dépend pas du code. Tout se rejoint en phase 3.

## Équipe & répartition

| Membre | Rôle | Livrables typiques |
|--------|------|--------------------|
| **Thyraël** (@Cacahouetes) | Coordination, **théorie & preuves**, **review de code** | roadmap & issues, `docs/modele.md` + démonstrations, relecture des PR, garant des conventions, plan du rapport |
| **Fahreddin** (@alpikespot) | **Cœur du projet** : graphes & algorithmes | structures graphe / arêtes, Dijkstra, fourmis, boucle de simulation, export CSV, tests |
| **Ulysse** (@FurialPrimus) | **Interface & fonctions** : front de la simulation | rendu Raylib (graphe, fourmis, courbes), panneau de paramètres, contrôles, fonctions utilitaires |

Chacun reste libre d'aider ailleurs ; toute PR est relue par un autre membre
(Thyraël par défaut).

## Structure du repo (cible)

Migration progressive depuis l'existant (`base.*`, `graph.*`, `main.c`) :

```
The-Ants/
├── README.md
├── Makefile
├── .gitignore
├── LICENSE                  # GPL-3.0
├── include/
│   ├── core/                # graph.h, ants.h, sim.h, dijkstra.h — SANS raylib
│   └── render/              # ui.h, graph_view.h, curves.h
├── src/
│   ├── core/                # graphe, fourmis, simulation, Dijkstra
│   ├── render/              # affichage Raylib uniquement
│   └── main.c               # orchestration : init, update, draw
├── tests/                   # tests unitaires du noyau
├── docs/
│   ├── sujet.md             # énoncé officiel (lecture seule)
│   ├── conventions.md       # guide Git & rédaction — À LIRE EN PREMIER
│   ├── modele.md            # hypothèses, formules, démonstrations
│   ├── journal.md           # décisions datées (qui, quoi, pourquoi)
│   └── rapport/             # rapport final + figures
├── data/
│   ├── graphs/              # graphes de test / presets
│   └── runs/                # exports CSV des simulations
└── tools/                   # scripts d'analyse et de tracé hors-ligne
```

**Règle d'or :** `core/` n'inclut jamais `raylib.h`. Le rendu *lit* l'état de la
simulation et ne le modifie que via l'API de paramètres.

## Conventions de travail

👉 **Le guide complet est dans [`docs/conventions.md`](docs/conventions.md)** :
branches, commits, push, pull requests, issues, `.gitignore`, conventions de
code, rédaction des docs. **À lire une fois en entier avant de coder.**

Les règles d'or, en résumé :

1. On ne code **jamais sur `main`** : une branche par tâche (`feat/…`, `fix/…`,
   `theo/…`), créée à partir d'un `main` à jour.
2. Toute fusion passe par une **PR relue par un autre membre** (Thyraël par
   défaut), puis *Squash and merge*.
3. Un commit = un changement cohérent **qui compile**, message clair à
   l'impératif. Aucun fichier généré dans git (binaire, `.o`, CSV).
4. `core/` n'inclut jamais `raylib.h` ; C99, `-Wall -Wextra`, zéro warning ;
   une fonction du noyau = un test.
5. Toute décision de modèle → `docs/journal.md` ; tout paramètre justifié dans
   `docs/modele.md` **avant** d'être codé.
6. **Même graine ⇒ même simulation** (mesures reproductibles).

## Prise en main

Prérequis : `gcc`, `make`, **Raylib** (installée système pour l'instant).

```bash
git clone https://github.com/Cacahouetes/The-Ants.git
cd The-Ants
make run     # compile et lance la fenêtre
make clean   # nettoie
```

Première contribution ? Lis [`docs/conventions.md`](docs/conventions.md) puis
prends une issue dans la phase en cours. Cibles à venir : `make test`,
`make debug`, `make headless`.

## Points à brainstormer ensemble

Avant de foncer chacun de son côté :

1. **Hypothèses de la v1** (atelier modèle, phase 2) — conditionne toute la théorie.
2. **Contrat core ↔ render** (fin phase 1) : quelles structs et fonctions le
   rendu a le droit d'appeler.
3. **Écarts théorie / simulation** (phase 3) : bug, ou hypothèse trop naïve ?
4. **Protocole de mesure** (phase 5) : combien de runs, quelles graines, quels
   indicateurs.
5. **Plan du rapport et de la soutenance** (phase 6).
