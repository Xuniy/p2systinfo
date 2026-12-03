# p2systinfo

Groupe 60

DRUART Antoie 
Noma : 35592400 
KOTONSKI Jeremy 
Noma : 35202400


A lancer depuis la racine du projet :

| `make` ou `make all` | Compile tous les programmes dans `build/` (POSIX, TAS, TATAS et comparaison des verrous). |
| `make part1` | Compile uniquement les programmes POSIX dans `build/part1/`. |
| `make lock` | Compile le programme de comparaison des verrous TAS et TATAS dans `build/part2/compare_lock`. |
| `make test` | Compile les programmes puis lance tous les benchmarks via `experiments.sh`. Les résultats CSV sont enregistrés dans `results/`. |
| `make plots` | Génère les graphes PDF dans `results/` à partir des CSV existants. Lancer `make test` auparavant. |
| `make clean` | Supprime `build/` et `results/`, y compris les CSV et les graphes. |
