#include<stdio.h>
#include<pthread.h>
#include<unistd.h>

#define BUFFER_SIZE 5

int buffer[BUFFER_SIZE];
int prod_idx = 0, con_idx = 0, n_items = 0;

pthread_mutex_t mutex;
pthread_cond_t not_full, not_empty;

void* producer(void* args){
    while(1){
        int item = 1; //random integer value 1 for an item

        pthread_mutex_lock(&mutex);

        while(n_items == BUFFER_SIZE){
            pthread_cond_wait(&not_full, &mutex);
        }

        buffer[prod_idx] = item;
        printf("Item placed at %d \n", prod_idx);
        prod_idx = (prod_idx + 1) % BUFFER_SIZE;
        n_items++;

        pthread_cond_signal(&not_empty);
        pthread_mutex_unlock(&mutex);

        sleep(1);
    }

    return NULL;
}

void* consumer(void* args){
    while(1){
        int item;

        pthread_mutex_lock(&mutex);

        while(n_items == 0){
            pthread_cond_wait(&not_empty, &mutex);
        }

        item = buffer[con_idx];
        printf("Item retrieved from %d \n", con_idx);
        con_idx = (con_idx + 1) % BUFFER_SIZE;
        n_items--;

        pthread_cond_signal(&not_full);
        pthread_mutex_unlock(&mutex);

        sleep(1);
    }

    return NULL;
}


int main(){
    pthread_t prod1, prod2, con; // Two producers just for experimenting

    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&not_full, NULL);
    pthread_cond_init(&not_empty, NULL);
    
    pthread_create(&prod1, NULL, producer, NULL);
    pthread_create(&prod2, NULL, producer, NULL);
    pthread_create(&con, NULL, consumer, NULL);

    pthread_join(prod1, NULL);
    pthread_join(prod2, NULL);
    pthread_join(con, NULL);

    return 0;
}