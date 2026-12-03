#!/usr/bin/env bash
set -euo pipefail #Oblige le script à s'arrêter en cas d'erreur, de variable non définie ou d'échec d'une commande dans un pipeline

BUILD_DIR="${1:-build/part2/tas}" # Répertoire de construction
OUTPUT_DIR="${2:-output/part2/tas}" # Répertoire de sortie
THREADS=(2 4 8 16 32) #Valeurs des threads à tester
REP=5 #5 exécutions pour chaque nombre de threads
mkdir -p "$OUTPUT_DIR" #Créer le répertoire de sortie s'il n'existe pas

run_benchmark() {
    local program="$1" #Nom du programme à exécuter
    local arguments="$2" #Type d'arguments à passer au programme (one ou two)
    local exe="$BUILD_DIR/$program" #Chemin vers l'exécutable du programme
    local csv="$OUTPUT_DIR/${program}.csv" #Chemin vers le fichier CSV de sortie
    if [ ! -x "$exe" ]; then
        echo "Le fichier source $exe n'existe pas ou n'est pas exécutable"
        exit 1 #Erreur si le fichier source n'existe pas ou n'est pas exécutable
    fi

    
    echo "threads,rep,duration_sec" > "$csv" #On crée le fichier CSV et on écrit l'en-tête

    for i in "${THREADS[@]}"; do #Pour chaque nombre de threads à tester
        for j in $(seq 1 "$REP"); do #5 répétitions pour chaque nombre de threads
            local start_ns end_ns duration #On mesure le temps d'exécution en nanosecondes
            echo "$program : $i threads, mesure $j/$REP" >&2
            start_ns=$(date +%s%N) #On récupère le temps de début en nanosecondes

            if [ "$arguments" = "one" ]; then
                "$exe" "$i" >/dev/null #On exécute le programme avec un seul argument (le nombre de threads) et on redirige la sortie vers /dev/null
            elif [ "$arguments" = "two" ]; then
                local split=$((i / 2))
                "$exe" "$split" "$split" >/dev/null #On divise le nombre de threads en deux pour les programmes qui prennent deux arguments et on redirige la sortie vers /dev/null
            else
                echo "Arguments invalides pour le programme $program" >&2
                exit 1 #Erreur si les arguments sont invalides pour le programme
            fi

            end_ns=$(date +%s%N) #On récupère le temps de fin en nanosecondes
            duration=$(awk "BEGIN { printf \"%.6f\", ($end_ns - $start_ns) / 1000000000 }") #On calcule la durée en secondes avec 6 décimales
            echo "$i,$j,$duration" >> "$csv" #On écrit le nombre de threads, la répétition et la durée dans le fichier CSV
            echo "$i,$j,$duration" #On écrit le nombre de threads, la répétition et la durée dans le terminal
        done
    done 
}
run_benchmark "philosophes" "one" #On appelle la fonction avec les 3 fichiers sources à tester
run_benchmark "producer_consumer" "two"
run_benchmark "reader_writer" "two"


