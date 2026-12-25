# k-means-C-COVID19
Implementation of the K-means algorithm in C using COVID-19 data

## Contenu du dépôt
- `k-means_COVID19.c` : code source principal du programme.
- `Country-wise-COVID-cases.csv` : jeu de données provenant de **Kaggle** contenant les statistiques par pays (cas confirmés, décès, guérisons, pourcentages de décès et de guérison).

## Fonctionnement du programme
1. **Chargement des données** : lecture du fichier CSV (jusqu'à `max` pays) en utilisant les pourcentages de décès (`x`) et de guérison (`y`).
2. **Initialisation** : saisie du nombre de centres `k` et de leurs coordonnées de départ.
3. **Algorithme K-Means** (boucle jusqu'à convergence) :
   - `calculer_distance` : calcule la distance euclidienne entre un pays et un centre à l'aide de `sqrt()` (`<math.h>`).
   - `affecter_points` : associe chaque pays au centre le plus proche et vérifie s'il y a eu au moins un changement de groupe.
   - `mettre_a_jour_centres` : recalcule la position de chaque centre en faisant la moyenne des coordonnées des pays de son groupe.
4. **Résultats** : affiche le nombre de tours nécessaires pour atteindre la convergence, les coordonnées des centres finaux et le groupe attribué à chaque pays.

## Compilation et exécution

Placez le fichier `Country-wise-COVID-cases.csv` dans le même dossier que `kmeans.c`, puis compilez et exécutez avec `gcc` :

```bash
gcc k-means_COVID19.c -o kmeans.exe -lm
```

Sous Windows :
```bash
.\kmeans.exe
```

Sous Linux / macOS :
```bash
./kmeans
```
