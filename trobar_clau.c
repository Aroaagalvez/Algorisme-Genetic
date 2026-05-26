#include <stdio.h> 
#include <stdlib.h> 
#include <time.h> 
#include "algorisme_genetic.h" 

int main(int argc, char *argv[]){ 

    int G, N, K; 
    float PROB_M; 

    llegir_parametres(argc, argv, &G, &N, &PROB_M, &K ); 
    srand(time(NULL)); 

    int **taula_ini; 
    reservar_taula(&taula_ini, N);  
    inicialitzar_taula(taula_ini, N);  //inicialitzar taula 0 o 1 

    int **taula_act; 
    reservar_taula(&taula_act, N);  

    int *merror; 
    merror= malloc(G*sizeof(int)); 

    int **millors_cromosomes; 
    reservar_taula(&millors_cromosomes, G); 

    for (int i=0; i<G; i++){ 
        seleccio(taula_ini, taula_act, K, N); 
        encreuament(taula_act, N); 
        mutacio( taula_act, PROB_M, N); 
        supervivencia(taula_ini, taula_act, N); 
        trobar_millor_error( taula_ini, merror, millors_cromosomes, N, i); 
    } 

    trobar_clau(merror, millors_cromosomes, G); 
    alliberar_taula(taula_ini, N); 
    alliberar_taula(taula_act, N); 

} 