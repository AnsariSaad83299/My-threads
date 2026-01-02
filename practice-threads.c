#include<pthread.h>
#include<stdio.h>

void* thread1(void* arg){
    // for(int i = 0; i <= 9; i++){
    //     printf("%d \n", i);
    // }
    printf("Thread1 \n");
    return NULL;

}

void* thread2(void* arg){
    // for(int i = 10; i <= 19; i++){
    //     printf("%d \n", i);
    // }
    printf("Thread2 \n");
    return NULL;

}
void main(){
    pthread_t t1;
    pthread_t t2;

    pthread_create(&t1, NULL, thread1, NULL);
    pthread_create(&t2, NULL, thread2, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
}