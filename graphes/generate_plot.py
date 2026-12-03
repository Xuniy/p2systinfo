import pandas as pd
import matplotlib.pyplot as plt
from pathlib import Path

RESULT_DIR = "results"
OUTPUT_DIR = "results"

"""
Entrée : chemin csv de benchmark
Sortie : DataFrame (de panda)
Fonction qui transforme les données de csv en objet exploitable pour matplotlib
"""
def make_stats(csv_path):
    df = pd.read_csv(csv_path)
    stats_df = df.groupby("threads")["duration_sec"].agg(mean="mean", std="std").reset_index().sort_values("threads")
    return stats_df


"""
Entrée : noms_fichiers, noms des graphes, versions des graphes 
Sortie : Void
Création de graphes pour chaque problème du projet avec les 3 versions (POSIX, TAS, TATAS) + graphe 
Compare Lock

"""

def creation_graphes(nom_graphes, titre, versions):
    plt.figure(figsize=(8, 5))
    for label, suffixe in versions.items():
        stati = make_stats(Path(RESULT_DIR) / (nom_graphes + suffixe + ".csv"))
        plt.errorbar(
            stati["threads"],
            stati["mean"],
            yerr=stati["std"].fillna(0),
            marker="o",
            capsize=4,
            label=label,
        )
    plt.title(titre)
    plt.xlabel("Nombre de threads")
    plt.ylabel("Temps moyen (s)")
    plt.xticks(stati["threads"])
    plt.ylim(bottom=0)
    plt.grid(True, linestyle="--", alpha=0.6)
    plt.legend()

    Path(OUTPUT_DIR).mkdir(exist_ok=True)
    plt.savefig(Path(OUTPUT_DIR) / (nom_graphes + ".pdf"), bbox_inches="tight")
    plt.close()

versions = {"POSIX": "", "TAS": "_tas", "TATAS": "_tatas"}

creation_graphes("philosophes", "Philosophes", versions)
creation_graphes("producer_consumer", "Producteurs-consommateurs", versions)
creation_graphes("reader_writer", "Lecteurs-écrivains", versions)
creation_graphes("compare_lock", "Comparaison des verrous", {"TAS": "_tas", "TATAS": "_tatas"})
