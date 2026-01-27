# TP Algorithmique du Texte - Aho-Corasick

Implémentation de l'algorithme d'Aho-Corasick en C avec deux variantes : matrice de transitions et listes chaînées d'adjacence.

---

## 📁 Structure du projet
```
TP3-ufr/
├── src/
│   ├── genere-texte.c       # Générateur de textes aléatoires
│   ├── genere-mots.c        # Générateur de mots aléatoires
│   ├── ac-matrice.c         # Aho-Corasick avec matrice de transitions
│   ├── ac-liste-chainee.c   # Aho-Corasick avec listes chaînées
│   ├── file.c               # File (queue) pour le BFS
│   └── benchmark.c          # Programme de benchmarking automatisé
│
├── include/
│   └── file.h               # Header pour la file
│
├── obj/                     # Fichiers objets (généré automatiquement)
│
├── data/                    # Données générées (créé par benchmark)
│   ├── textes/              # Textes de 5M caractères
│   └── mots/                # Ensembles de mots
│
├── results/                 # Résultats des benchmarks
│   ├── benchmark_results.csv
│   └── benchmark_analysis.png
│
├── Makefile                 # Compilation
├── analyze.py               # Script d'analyse et génération de graphiques
└── README.md                # Ce fichier
```

---

## 🔧 Compilation

### Compiler tous les exécutables
```bash
make
```

Cela génère :
- `genere-texte`
- `genere-mots`
- `ac-matrice`
- `ac-liste-chainee`
- `benchmark`

### Nettoyer
```bash
make clean
```

Supprime les fichiers objets, exécutables et données générées.

---

## 🚀 Utilisation

### 1. Générateur de texte

Génère un texte aléatoire de longueur donnée sur un alphabet de taille spécifiée.

**Syntaxe :**
```bash
./genere-texte <longueur> <taille_alphabet>
```

**Exemples :**
```bash
# Générer 1000 caractères sur alphabet {a, b, c, d}
./genere-texte 1000 4 > texte.txt

# Générer 5M caractères sur alphabet {a, b}
./genere-texte 5000000 2 > texte_binaire.txt
```

**Paramètres :**
- `longueur` : Nombre de caractères à générer (entier positif)
- `taille_alphabet` : Taille de l'alphabet, entre 1 et 26
  - 2 → {a, b}
  - 4 → {a, b, c, d}
  - 26 → {a, b, ..., z}

---

### 2. Générateur de mots

Génère un ensemble de mots aléatoires de longueurs variables.

**Syntaxe :**
```bash
./genere-mots <nombre> <longueur_min> <longueur_max> <taille_alphabet>
```

**Exemples :**
```bash
# Générer 100 mots de 5 à 15 caractères sur alphabet de taille 4
./genere-mots 100 5 15 4 > mots.txt

# Générer 50 mots de 10 à 20 caractères sur alphabet de taille 20
./genere-mots 50 10 20 20 > mots_longs.txt
```

**Paramètres :**
- `nombre` : Nombre de mots à générer
- `longueur_min` : Longueur minimale d'un mot
- `longueur_max` : Longueur maximale d'un mot (≥ longueur_min)
- `taille_alphabet` : Taille de l'alphabet (1-26)

**Sortie :** Un mot par ligne

---

### 3. Recherche Aho-Corasick

Recherche un ensemble de mots dans un texte et compte le nombre total d'occurrences.

**Syntaxe :**
```bash
./ac-matrice <fichier_mots> <fichier_texte>
./ac-liste-chainee <fichier_mots> <fichier_texte>
```

**Exemples :**
```bash
# Avec implémentation matrice
./ac-matrice mots.txt texte.txt

# Avec implémentation liste chaînée
./ac-liste-chainee mots.txt texte.txt
```

**Paramètres :**
- `fichier_mots` : Fichier contenant les mots à chercher (un par ligne)
- `fichier_texte` : Fichier contenant le texte où chercher

**Sortie :** Un seul nombre (nombre total d'occurrences trouvées)

**Exemple :**
```bash
$ ./ac-matrice mots.txt texte.txt
42
```

---

## 📊 Benchmarking

### Lancer le benchmark complet

Le programme `benchmark` effectue automatiquement :
1. Génération de 4 textes de 5 000 000 caractères (alphabets : 2, 4, 20, 70)
2. Génération de 12 ensembles de 100 mots (3 plages × 4 alphabets)
   - Longueurs : 5-15, 15-30, 30-60
3. Exécution de 24 tests (4 textes × 3 ensembles × 2 implémentations)
4. Mesure des temps d'exécution
5. Sauvegarde des résultats dans `results/benchmark_results.csv`

**Commandes :**
```bash
# 1. Compiler
make

# 2. Lancer le benchmark (prend 5-10 minutes)
./benchmark

# 3. Générer les graphiques
python3 analyze.py
```

---

## 📈 Analyse des résultats

Le script Python `analyze.py` génère :

### Fichiers de sortie

- **`results/benchmark_analysis.png`** : Graphiques de performance
  - Performance globale par alphabet
  - Impact de la longueur des mots
  - Heatmaps des temps d'exécution
  - Comparaison Matrice vs Liste chaînée