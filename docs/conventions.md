# Guide de travail — The Ants

Ce guide est écrit pour des débutants GitHub. **Lis-le une fois en entier**,
puis utilise-le comme mémo. Objectif : chacun code tranquillement dans sa
branche, et on fusionne dans `main` sans casse et sans perte.

---

## 0. Le modèle mental de Git (2 minutes)

Cinq mots de vocabulaire, et tout le reste devient logique :

| Mot | Ce que c'est |
|-----|--------------|
| **commit** | Une « photo » datée de tout le projet, avec un message qui explique le changement. C'est l'unité de base de l'historique. |
| **branche** | Une ligne du temps parallèle. `main` = la version officielle stable. Ta branche `feat/x` = ton chantier personnel, invisible pour les autres tant qu'il n'est pas fusionné. |
| **push / pull** | `push` = envoyer tes commits locaux vers GitHub. `pull` = récupérer ceux des autres. Ton PC et GitHub ont chacun leur copie de l'historique. |
| **PR (pull request)** | Une demande de fusion : « ma branche est prête, relisez-la avant qu'elle entre dans `main` ». C'est là qu'on se relit. |
| **issue** | Un ticket qui décrit une tâche à faire (quoi, pourquoi, critères de réussite). C'est notre to-do list partagée. |

Le cycle complet d'une tâche :

```text
main :      A───B───────────────────M        ← M = ta tâche fusionnée
                 \                 /
feat/aretes :     C───D───E───(PR)           ← tes commits, chez toi
```

Pour voir l'historique en image : `git log --oneline --graph --all`.

---

## 1. Mise en place (une seule fois)

### Chacun

```bash
git config --global user.name "Prénom Nom"
git config --global user.email "ton-email-github@exemple.fr"
git clone https://github.com/Cacahouetes/The-Ants.git
cd The-Ants
make run        # vérifie que tout compile et se lance
```

### Thyraël (réglages du repo GitHub)

1. **Protéger `main`** : repo → *Settings* → *Branches* → *Add branch protection
   rule* → nom : `main` → cocher **Require a pull request before merging** et
   **Require approvals** (1) → *Create*. Effet : plus personne ne peut pousser
   directement sur `main`, même par erreur.
2. **Créer les labels** : *Issues* → *Labels* → `core`, `render`, `theorie`,
   `infra`, `docs`, `bug`.
3. **Créer les milestones** : *Issues* → *Milestones* → une par phase
   (« Phase 0 — Socle », « Phase 1 — Graphes », … « Phase 6 — Rapport »).
4. Créer les issues de lancement (liste en section 6).

---

## 2. Les branches

**Règles :**

- On ne code **jamais** sur `main`. Jamais. `main` ne bouge que par fusion de PR.
- **1 branche = 1 tâche = 1 issue.** Pas de branche fourre-tout « dev-fahreddin ».
- Une branche vit **quelques jours maximum**. Plus elle traîne, plus elle
  diverge de `main`, plus la fusion sera douloureuse.
- Une branche fusionnée est **supprimée**, jamais réutilisée.

**Nom :** `type/sujet-court`, en minuscules, mots séparés par des tirets.

| Type | Quand | Exemples |
|------|-------|----------|
| `feat/` | nouvelle fonctionnalité | `feat/aretes-pheromones`, `feat/panneau-parametres` |
| `fix/` | correction de bug | `fix/evaporation-negative` |
| `refactor/` | réécriture sans changer le comportement | `refactor/core-sans-raylib` |
| `docs/` | documentation | `docs/modele-v1` |
| `theo/` | travail théorique (maths) | `theo/deux-chemins-convergence` |
| `test/` | ajout de tests | `test/dijkstra-cas-connus` |
| `infra/` | Makefile, gitignore, outillage | `infra/cible-debug` |

**Commandes :**

```bash
git switch main            # aller sur main
git pull                   # le mettre à jour (IMPORTANT avant de créer une branche)
git switch -c feat/aretes  # créer ET aller sur sa nouvelle branche
git branch                 # voir toutes les branches locales, * = où tu es
git switch feat/aretes     # changer de branche
```

---

## 3. Les commits

Un commit doit être **un changement cohérent qui compile** : « ajoute la struct
Arête », pas « avancé un peu sur plein de trucs ». Petit et fréquent : mieux
vaut 5 petits commits qu'un monstre de 800 lignes.

**Message :** à l'impératif, en français, ≤ 72 caractères, il dit *ce que fait
le commit*. Si le « pourquoi » n'est pas évident, ajoute un corps de message
après une ligne vide (`git commit` sans `-m` ouvre l'éditeur).

| ✅ Bon message | ❌ Mauvais message |
|---------------|-------------------|
| `ajoute la struct Arete avec longueur et pheromone` | `test` |
| `corrige le tirage aleatoire qui excluait le dernier sommet` | `fix bug` |
| `separe RenderNode du noyau graphe` | `ça avance hein?` |
| `prouve la convergence du cas a deux chemins (H1-H3)` | `mise a jour` |

**Commandes :**

```bash
git status                     # quels fichiers ont changé ?
git diff                       # voir le détail des modifications
git add src/core/graph.c include/core/graph.h   # préparer DES fichiers précis
git commit -m "ajoute la struct Arete avec longueur et pheromone"
```

`git add` = « je mets ces fichiers dans la prochaine photo ». `git commit` =
« je prends la photo ». Rien n'est envoyé sur GitHub tant que tu n'as pas
`push` (section 4).

**Interdits dans un commit :** le binaire `main`, les `.o`, les CSV de runs,
les réglages perso d'éditeur → tout ça est dans `.gitignore` (section 7).

---

## 4. Push & Pull Request, pas à pas

Scénario complet d'une tâche, du début à la fin :

```bash
# 1. Partir d'un main à jour
git switch main
git pull

# 2. Créer sa branche
git switch -c feat/aretes

# 3. Coder, commiter (répéter autant que nécessaire)
git add src/core/graph.c include/core/graph.h
git commit -m "ajoute la struct Arete avec longueur et pheromone"

# 4. Envoyer sa branche sur GitHub (la 1re fois : -u ; ensuite : git push)
git push -u origin feat/aretes
```

5. **Ouvrir la PR** sur GitHub : un bandeau jaune *« Compare & pull request »*
   apparaît sur la page du repo → clique. (Sinon : onglet *Pull requests* →
   *New pull request*, base = `main`, compare = `feat/aretes`.)
   - **Titre** : clair, comme un bon commit.
   - **Description** : remplis le modèle ci-dessous, avec `Closes #N` (numéro
     de l'issue) → l'issue se fermera automatiquement à la fusion.
   - **Reviewers** (colonne de droite) : Thyraël, ou un autre membre.

   ```markdown
   ### Quoi
   Ce que change cette PR, en 1–3 phrases.

   ### Pourquoi
   Closes #12

   ### Comment tester
   - [ ] `make` compile sans warning
   - [ ] `make test` passe
   - [ ] `make run` → on observe que…

   ### Captures d'écran (si rendu)
   ```

6. **Relecture** : le reviewer commente, demande des changements. Tu corriges
   par de **nouveaux commits sur la même branche**, tu `push` → la PR se met à
   jour toute seule. On ne ferme jamais une PR pour la rouvrir.
7. **Fusion** : quand c'est approuvé, bouton vert **Squash and merge**.
   *Squash* = GitHub écrase tous les commits de ta branche en **un seul commit
   propre** sur `main` → l'historique de `main` reste lisible (1 commit = 1
   tâche). Puis clique **Delete branch** (supprime la branche côté GitHub).
8. **Tout le monde** se resynchronise :

   ```bash
   git switch main
   git pull
   git branch -D feat/aretes   # -D majuscule : normal après un squash
   ```

**Règles PR :**

- On ne fusionne **jamais sa propre PR sans relecture** d'un autre membre.
- Une PR reste petite (idéalement < ~300 lignes modifiées). Une grosse tâche ?
  Découpe-la en plusieurs issues → plusieurs petites PR.
- La branche `main` doit compiler et tourner après chaque fusion.

---

## 5. Rester à jour, conflits, et petites urgences

**Prendre l'habitude, chaque session de travail :**

```bash
git switch main && git pull    # avant de créer une branche
```

**Si `main` a avancé pendant que tu travaillais** (quelqu'un a fusionné une PR) :

```bash
git switch main && git pull    # récupérer le nouveau main
git switch feat/aretes
git merge main                 # l'intégrer dans ta branche
```

**Conflit de fusion ?** Ça arrive quand deux personnes ont modifié les mêmes
lignes. Git ouvre les fichiers concernés avec des marqueurs :

```text
<<<<<<< HEAD
ta version
=======
la version de main
>>>>>>> main
```

Tu édites le fichier à la main pour garder le bon mélange (souvent : les deux
idées combinées), tu retires les marqueurs, puis :

```bash
git add le-fichier-conflit
git commit                     # conclut la fusion
```

En cas de doute, appelle un autre membre : un conflit se règle mieux à deux.

**FAQ des petites urgences :**

- *« J'ai commité sur `main` par erreur (sans push) »* :
  ```bash
  git switch -c feat/ma-tache      # tes commits partent sur la nouvelle branche
  git switch main
  git reset --hard origin/main     # main local redevient identique à GitHub
  git switch feat/ma-tache
  ```
  ⚠️ `reset --hard` efface les modifications non commitées. À ne faire que dans
  ce cas précis.
- *« J'ai oublié un fichier dans mon dernier commit (pas encore push) »* :
  `git add le-fichier` puis `git commit --amend --no-edit`.
- *« Mon push est refusé »* : quelqu'un a poussé sur la même branche avant toi.
  `git pull`, résous l'éventuel conflit, puis `git push`.

---

## 6. Les issues

Une issue = **une tâche décrite avant d'être faite**. C'est ce qui empêche le
projet de partir dans tous les sens : on sait qui fait quoi, pourquoi, et quand
c'est fini.

**Créer :** onglet *Issues* → *New issue* → titre + description (modèle
ci-dessous) → colonne de droite : **Assignees** (le responsable), **Labels**
(`core`, `render`, `theorie`, `infra`, `docs`, `bug`), **Milestone** (la phase).

**Titre :** préfixé par le domaine, ex. `[core] Ajouter les arêtes pondérées`.

**Modèle de description :**

```markdown
### Contexte
Pourquoi cette tâche existe (lien avec la roadmap / une question du sujet).

### À faire
- [ ] …
- [ ] …

### Critères d'acceptation (quand est-ce « fini » ?)
- [ ] `make` compile sans warning
- [ ] `make test` passe
- [ ] Résultat observable : … (ex. « Dijkstra renvoie 7 sur le graphe test n°2 »)

### Notes
Pistes, liens, questions en suspens.
```

**Le lien issue ↔ branche ↔ PR :** l'issue #12 « arêtes pondérées » → branche
`feat/aretes-pheromones` → PR contenant `Closes #12` → à la fusion, l'issue se
ferme toute seule. On garde la trace de tout.

**Issues de lancement à créer** (une ligne = une issue) :

| Titre | Label | Assigné | Milestone |
|-------|-------|---------|-----------|
| [infra] .gitignore + retirer binaire et .o du suivi | infra | Thyraël | Phase 0 |
| [infra] Protéger main, créer labels et milestones | infra | Thyraël | Phase 0 |
| [core] Séparer core/render : graph.h sans raylib | core | Fahreddin | Phase 0 |
| [infra] Makefile : cibles test et debug | infra | Fahreddin | Phase 0 |
| [docs] sujet.md + squelettes modele.md / journal.md | docs | Thyraël | Phase 0 |
| [core] Struct Arête (longueur, τ) + API graphe | core | Fahreddin | Phase 1 |
| [core] Générateurs : deux chemins, grille, aléatoire | core | Fahreddin | Phase 1 |
| [core] Dijkstra + tests sur cas connus | core | Fahreddin | Phase 1 |
| [render] Éditeur souris : ajout/suppression nœuds et arêtes | render | Ulysse | Phase 1 |
| [theorie] Atelier modèle v1 : hypothèses dans modele.md | theorie | Thyraël | Phase 2 |
| [theorie] Étude deux chemins : points fixes, convergence, évaporation | theorie | Thyraël | Phase 2 |
| [core] Fourmis : déplacement, choix, dépôt | core | Fahreddin | Phase 3 |
| [core] Boucle déterministe + évaporation + export CSV / headless | core | Fahreddin | Phase 3 |
| [theorie] Confrontation prédictions / simulation | theorie | Thyraël | Phase 3 |
| [render] Vue graphe + fourmis (τ → épaisseur/couleur) | render | Ulysse | Phase 4 |
| [render] Panneau de paramètres + contrôles | render | Ulysse | Phase 4 |
| [render] Courbes τ(t) en temps réel | render | Ulysse | Phase 4 |
| [docs] Rapport + soutenance | docs | Thyraël | Phase 6 |

(Les issues de phase 5 seront créées à partir des résultats de la phase 3 :
on ne sait pas encore quels enrichissements seront motivés.)

---

## 7. Le `.gitignore`

Git suit tous les fichiers qu'on lui donne… sauf ceux listés dans `.gitignore`
(à la racine du repo). On n'y commit **jamais** : ce qui se régénère (binaire,
`.o`, CSV de runs) et ce qui est personnel (réglages d'éditeur).

Contenu pour ce projet :

```gitignore
# Binaires et fichiers objets
main
*.o
*.exe
build/

# Données générées par les simulations
data/runs/

# Réglages personnels d'éditeur
.vscode/

# Système
.DS_Store
```

⚠️ `.gitignore` n'agit **pas** sur les fichiers **déjà suivis**. Or le binaire
`main`, les `.o` et `.vscode/` sont déjà dans le repo. Il faut d'abord les
retirer du suivi (sans les supprimer du disque) :

```bash
git rm --cached main src/*.o
git rm -r --cached .vscode
git add .gitignore
git commit -m "retire les fichiers generes du suivi et ajoute .gitignore"
```

(À faire via une branche + PR, comme tout le reste : `infra/gitignore`.)

---

## 8. Conventions de code C

- **C99**, compilation `-Wall -Wextra` : **aucun warning toléré**.
- Nommage :

  | Élément | Style | Exemple |
  |---------|-------|---------|
  | Types / structs | `PascalCase` | `Node`, `Edge`, `SimState` |
  | Fonctions | `snake_case` + préfixe de module | `graph_add_edge`, `ant_step`, `sim_update`, `ui_draw_curves` |
  | Variables / champs | `snake_case` | `node_count`, `pheromone` |
  | Constantes / macros | `MAJUSCULES` | `MAX_NODES` |
  | Fichiers | `snake_case` | `graph.c`, `graph_view.c` |

  Le code existant (`AddNode`, `nodeNum`…) sera migré au fil des refactorings,
  pas en une fois.
- **Pas de variables globales** : l'état vit dans des structs passées par
  pointeur.
- Toute allocation a son `free` ; `make debug` (sanitizers) doit passer.
- Chaque header a ses gardes (`#ifndef … #define … #endif`).
- **Une fonction du noyau = un test** dans `tests/` ; `make test` avant chaque PR.
- `core/` n'inclut **jamais** `raylib.h` : positions en `double x, y` dans le
  noyau, conversion en `Vector2` uniquement dans le rendu.
- Commentaires en français, pour expliquer le *pourquoi*, pas le *quoi*.
- Simulation : pas de temps discret, **même graine ⇒ même simulation**.

---

## 9. Rédiger les docs : quoi, où, comment

### `docs/sujet.md` — l'énoncé (lecture seule)

Recopier **fidèlement** l'énoncé officiel (Sujet 4 : Les fourmis), avec sa
source et sa date. Les 6 questions + la question ouverte. On n'y modifie rien :
c'est la référence quand on se demande « est-ce qu'on répond au sujet ? ».

### `docs/modele.md` — le cœur mathématique

C'est **le** document du projet Maths en Jeans. Règles :

- Chaque affirmation est soit **prouvée** (Proposition + Preuve), soit
  étiquetée **Conjecture** / **Observé en simulation**. Jamais d'affirmation
  sans statut.
- Les formules sont en LaTeX (`$…$` et `$$…$$`), GitHub les affiche.
- Les **prédictions sont écrites et datées AVANT** la simulation qui les teste.
- Chaque paramètre ajouté a une **justification** (quelle faiblesse observée
  il corrige).
- Toute modification du modèle passe par une entrée dans `journal.md`.

Squelette :

```markdown
# Modèle — The Ants
> Version actuelle : v1 (brouillon). Toute modification → entrée dans journal.md.

## 1. Notations
| Symbole | Signification | Domaine |
|---------|---------------|---------|
| τ_e(t)  | phéromone sur l'arête e au pas t | ℝ₊ |
| …       | …             | …       |

## 2. Hypothèses (v1)
- **H1** — … (justification : …)
- **H2** — …

## 3. Règles du modèle
### 3.1 Choix d'une arête
### 3.2 Dépôt
### 3.3 Évaporation

## 4. Étude : réseau à deux chemins
### 4.1 Équations d'évolution
### 4.2 Points fixes et stabilité
### 4.3 Rôle de l'évaporation

## 5. Prédictions testables
| # | Prédiction | Mesure qui la teste | Statut |
|---|------------|---------------------|--------|
| P1 | … | … | à tester |

## 6. Paramètres
| Paramètre | Symbole | Rôle | Introduit en | Justification |
|-----------|---------|------|--------------|---------------|

## 7. Historique des versions
- v1 (date) : hypothèses initiales.
```

### `docs/journal.md` — les décisions datées

Une entrée par **décision**, de la plus récente à la plus ancienne. Ce qui y
va : choix d'hypothèses, changement de modèle, décision d'architecture,
protocole de mesure, changement de convention. Ce qui n'y va **pas** : « j'ai
codé la fonction X » (ça, c'est un commit).

Format d'une entrée (exemple fictif) :

```markdown
## 2026-12-10 — Dépôt au retour uniquement (H1)
- **Qui** : Thyraël, Fahreddin, Ulysse (atelier modèle)
- **Décision** : dans la v1, une fourmi ne dépose de la phéromone que sur le
  trajet retour, après avoir trouvé la nourriture.
- **Pourquoi** : c'est l'hypothèse la plus simple à mettre en équations ; le
  dépôt à l'aller serait du bruit avant la découverte.
- **Conséquences** : les équations de la section 3.2 de modele.md ; l'implémentation
  dans ant_step devra distinguer aller et retour.
```

### `docs/rapport/` — le rapport final

Plan cible (à affiner en phase 6) :

1. Introduction & problématique
2. Le modèle : hypothèses → règles → étude
3. Résultats théoriques (propositions + preuves)
4. La simulation : architecture, paramètres, protocole
5. Confrontation théorie / expérience
6. Exploitation : algorithme d'optimisation & comparaisons
7. Conclusion & ouvertures

Répartition indicative : Thyraël (2, 3), Fahreddin (4, 6), Ulysse (4 interface,
figures), relecture croisée. **Toute figure doit être régénérable** : elle vient
d'un CSV de `data/runs/` tracé par un script de `tools/`, jamais d'une capture d'écran manuelle.

---

## 10. Mémo quotidien

```bash
git switch main && git pull        # 1. partir à jour
git switch -c feat/ma-tache        # 2. créer sa branche (1 tâche = 1 issue)
# … coder …
git status                         # 3. voir l'état
git add src/core/graph.c           # 4. préparer des fichiers précis
git commit -m "ajoute …"           # 5. photographier (ça compile !)
git push -u origin feat/ma-tache   # 6. envoyer (1re fois ; ensuite git push)
# 7. GitHub : PR + "Closes #N" + reviewer → relecture → Squash and merge
git switch main && git pull        # 8. récupérer la fusion
git branch -D feat/ma-tache        # 9. nettoyer
```

**Les 6 règles d'or :**

1. Jamais de code sur `main` : une branche par tâche, née d'un `main` à jour.
2. Toute fusion = PR relue par un autre membre, puis *Squash and merge*.
3. Un commit = un changement cohérent qui compile, message à l'impératif.
4. Aucun fichier généré dans git ; `core/` sans raylib ; zéro warning.
5. Décision → `journal.md` ; paramètre → justifié dans `modele.md` avant le code.
6. Même graine ⇒ même simulation.
