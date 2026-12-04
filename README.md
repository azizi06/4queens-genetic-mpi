# ♛ Problème des 4 reines — Algorithme génétique parallèle (C++ / MPI)

Résolution du problème des 4 reines à l'aide d'un **algorithme génétique parallèle** utilisant le **modèle des îles** (*island model*) : chaque processus MPI fait évoluer sa propre population et échange périodiquement son meilleur individu avec son voisin dans un anneau.

Projet réalisé dans le cadre du cours de **calcul parallèle** — Université de Haute-Alsace (UHA), Mulhouse.

![C++](https://img.shields.io/badge/C%2B%2B-17-blue)
![MPI](https://img.shields.io/badge/MPI-OpenMPI%20%7C%20MPICH-green)

---

## 📌 Le problème

Placer **4 reines** sur un échiquier **4×4** sans qu'aucune ne puisse en attaquer une autre (pas deux reines sur la même ligne, la même colonne ou la même diagonale).

Le problème admet exactement **2 solutions** :

```
[1, 3, 0, 2]        [2, 0, 3, 1]
. Q . .             . . Q .
. . . Q             Q . . .
Q . . .             . . . Q
. . Q .             . Q . .
```

## 🧬 Principe de l'algorithme

| Élément | Choix d'implémentation |
|---|---|
| **Représentation** | Vecteur de 4 entiers (permutation de `0..3`) : l'indice = la ligne, la valeur = la colonne. Les conflits de lignes et de colonnes sont donc impossibles par construction. |
| **Fitness** | `0.6 × (1 − conflits/6) + 0.4 × (reines non attaquées/4)` — `conflits` = nombre de paires de reines en conflit diagonal. |
| **Sélection** | Tournoi |
| **Croisement** | À un point, avec réparation des doublons (première valeur non utilisée) |
| **Mutation** | Échange de deux gènes (*swap*) |
| **Remplacement** | Générationnel : les enfants remplacent tous les parents |
| **Terminaison** | Un individu avec 0 conflit est trouvé, ou `max_generations` atteint |

### Parallélisation (modèle des îles)

- Chaque **processus MPI** = une population indépendante.
- Toutes les `generation_isolee` générations, chaque processus envoie son **meilleur individu** au processus suivant (`rank + 1`) et reçoit celui du précédent (`rank − 1`) avec `MPI_Sendrecv` — topologie en **anneau**.
- L'individu reçu remplace un individu faible de la population locale.

```
  P0 ──► P1 ──► P2 ──► P3
  ▲                    │
  └────────────────────┘
```

## ⚙️ Paramètres

Définis en tête du fichier source :

| Constante | Valeur | Rôle |
|---|---|---|
| `taille_individus` | 4 | Nombre de reines |
| `taille_population` | 6 | Individus par processus |
| `probabilite_mutation` | 0.01 | Probabilité de mutation |
| `generation_isolee` | 4 | Période de migration (en générations) |
| `max_generations` | 100 | Nombre maximal de générations |
| `nbParents_selectioner` | 3 | Taille du tournoi |

## 📁 Structure du dépôt

```
.
├── src/
│   └── main.cpp          # Code source (algorithme génétique + MPI)
├── docs/
│   └── rapport.pdf       # Rapport (format IEEE)
├── README.md
└── LICENSE
```

## 🧪 Tests

Le fichier contient des tests unitaires (`assert`) pour la probabilité, le calcul des conflits, les reines bien positionnées et le croisement. Pour les lancer, appelez `test()` depuis `main()` à la place de `start()`.

## 🛣️ Limites connues et pistes d'amélioration

- [ ] **Mesurer les performances** (temps d'exécution, speed-up, nombre de générations en fonction du nombre de processus ; `<chrono>` est déjà inclus).
- [ ] **Diversifier la population initiale** (permutations aléatoires au lieu de `[0,1,2,3]` pour tous).
- [ ] **Terminaison globale** (`MPI_Allreduce` ou `MPI_Ibcast`) pour que tous les processus s'arrêtent ensemble.


## 📄 Rapport

Le rapport complet du projet est disponible dans [`docs/rapport.pdf`](docs/rapport.pdf).

## 👤 Auteur

**Mohammed Abdelaziz AZIZI** — Université de Haute-Alsace, Mulhouse (France)