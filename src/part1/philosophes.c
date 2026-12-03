#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define CYCLES 1000000

int num_philosophers;// Nombre de philosophes
pthread_mutex_t* forks;// Tableau de mutex représentant les fourchettes

void* philosopher(void* arg) {//On reçoit l'identifiant du philosophe en argument
    int id = *(int*)arg;
    free(arg);

    int left = id;
    int right = (id + 1) % num_philosophers;

    for (int i = 0; i < CYCLES; i++) {
        if (id % 2 == 0) {
            pthread_mutex_lock(&forks[left]);//On bloque les 2 forks pour que le philosophe puisse manger
            pthread_mutex_lock(&forks[right]);
        } else {
            pthread_mutex_lock(&forks[right]);//On inverse l'ordre des forks pour éviter le deadlock
            pthread_mutex_lock(&forks[left]);
        }

        pthread_mutex_unlock(&forks[right]);//On débloque les forks après avoir mangé
        pthread_mutex_unlock(&forks[left]);
    }
    return NULL;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <number_of_philosophers>\n", argv[0]);
        return EXIT_FAILURE; //Renvoie une erreur si le nombre de philosophes n'est pas fourni
    }

    num_philosophers = atoi(argv[1]);
    if (num_philosophers <= 0) {
        fprintf(stderr, "Number of philosophers must be > 0\n");
        return EXIT_FAILURE;//Renvoie une erreur si le nombre de philosophes est inférieur ou égal à 0
    }

    forks = malloc((size_t)num_philosophers * sizeof(pthread_mutex_t));
    pthread_t* philosophers = malloc((size_t)num_philosophers * sizeof(pthread_t));

    if (!forks || !philosophers) {
        perror("malloc");
        free(forks);
        free(philosophers);
        return EXIT_FAILURE;//Renvoie une erreur si l'allocation mémoire échoue
    }

    for (int i = 0; i < num_philosophers; i++) {
        pthread_mutex_init(&forks[i], NULL);//On initialise chaque fork a NULL
    }

    for (int i = 0; i < num_philosophers; i++) {
        int* id_ptr = malloc(sizeof(int));
        if (!id_ptr) {
            perror("malloc");
            return EXIT_FAILURE;//Renvoie une erreur si l'allocation mémoire échoue
        }
        *id_ptr = i;
        pthread_create(&philosophers[i], NULL, philosopher, id_ptr);//On crée un thread pour chaque philosophe en lui passant son identifiant
        free(id_ptr);//On libère la mémoire allouée pour l'identifiant du philosophe
    }

    for (int i = 0; i < num_philosophers; i++) {
        pthread_join(philosophers[i], NULL);//On attend que chaque thread se termine
        
    }

     for (int i = 0; i < num_philosophers; i++) {

        pthread_mutex_destroy(&forks[i]);//On détruit chaque fork après utilisation

     }

    free(forks);//On libère bien toute la mémoire allouée pour les forks et les philosophes
    free(philosophers);
    return 0;
}