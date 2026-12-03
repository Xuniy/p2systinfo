#include <pthread.h>
#include <semaphore.h>
#include <stdatomic.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>


int N_READERS;
int N_WRITERS;
int temp_ecriture = 0;
int temp_lecture = 0;

pthread_mutex_t mutex_current_readers = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_current_writers = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_compteurs = PTHREAD_MUTEX_INITIALIZER;

pthread_mutex_t z = PTHREAD_MUTEX_INITIALIZER; // Un seul lecteur à la fois peut attendre sur rsem
sem_t wsem;
sem_t rsem;


volatile size_t current_readers = 0;
volatile size_t current_writers = 0;

int compteur_lecture = 0;
int MAX_LECTURE = 25400;
int compteur_ecrivain = 0;
int MAX_ECRIVAIN = 6400;

void *reader(void *arg);
void *writer(void *arg);

int main(int argc, char *argv[]) {
    if (argc != 3) {
    printf("Mauvais arguments");
    return 1;
}
   
    
    N_WRITERS =  atoi(argv[1]);
    N_READERS = atoi(argv[2]);
    sem_init(&wsem, 0, 1);
    sem_init(&rsem, 0, 1);

    pthread_t ecrivains[N_WRITERS];
    pthread_t lecteurs[N_READERS];

    for (int i = 0; i < N_WRITERS; i++){
        pthread_create(&ecrivains[i], NULL, writer, NULL);
    }

    for (int i = 0; i < N_READERS; i++){
        pthread_create(&lecteurs[i], NULL, reader, NULL);

    }

    for (int i = 0; i < N_WRITERS; i++){
        pthread_join(ecrivains[i], NULL);
    }

    for (int i = 0; i < N_READERS; i++){
        
        pthread_join(lecteurs[i], NULL);
    }
        

        return 0;
    }

void* reader(void* arg) {
    


    while (1) {
        pthread_mutex_lock(&mutex_compteurs);
        if (compteur_lecture >= MAX_LECTURE) {
            pthread_mutex_unlock(&mutex_compteurs);
            break;
        }
        compteur_lecture++; // On réserve une lecture avant de libérer le mutex
        pthread_mutex_unlock(&mutex_compteurs);
        pthread_mutex_lock(&z);
        sem_wait(&rsem);
        {
            pthread_mutex_lock(&mutex_current_readers);
            current_readers++;
            if (current_readers == 1) {
                sem_wait(&wsem); // Le premier lecteur réserve la ressource pour tout le groupe
            }
            pthread_mutex_unlock(&mutex_current_readers);
        }
        sem_post(&rsem);
        pthread_mutex_unlock(&z);

        // On simule la lecture, plusieurs lecteurs peuvent lire en même temps
        for (int i=0; i<10000; i++);

        pthread_mutex_lock(&mutex_current_readers);
        current_readers--;
        if (current_readers == 0) {
            sem_post(&wsem); // Le dernier lecteur libère la ressource pour un écrivain
        }
        pthread_mutex_unlock(&mutex_current_readers);
    }
    return NULL;
}

void* writer(void* arg) {



    while (1) {
        pthread_mutex_lock(&mutex_compteurs);
        if (compteur_ecrivain >= MAX_ECRIVAIN) {
            pthread_mutex_unlock(&mutex_compteurs);
            break;
        }
        compteur_ecrivain++; // On réserve une écriture avant de libérer le mutex
        pthread_mutex_unlock(&mutex_compteurs);
        pthread_mutex_lock(&mutex_current_writers);
        current_writers++;
        if (current_writers == 1) {
            sem_wait(&rsem); // Le premier écrivain bloque les nouveaux lecteurs pour donner la priorité aux écrivains
        }
        pthread_mutex_unlock(&mutex_current_writers);
        sem_wait(&wsem);
        
        // On simule l'écriture pendant que la ressource est réservée
        for (int i=0; i<10000; i++);
        sem_post(&wsem);
        pthread_mutex_lock(&mutex_current_writers);
        current_writers--;
        if (current_writers == 0) {
            sem_post(&rsem); // Le dernier écrivain laisse les lecteurs entrer à nouveau
        }
        pthread_mutex_unlock(&mutex_current_writers);
    }
    return NULL;
}
