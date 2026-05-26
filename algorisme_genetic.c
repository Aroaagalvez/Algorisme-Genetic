#include "algorisme_genetic.h" 
#include <stdio.h> 
#include <stdlib.h> 
#include <stdbool.h> 
#include <time.h> 
#include <math.h> 

 

void llegir_parametres(int argc, char *argv[], int *G, int *N, float *PROB_M, int *K) { 

    *G = 100; 
    *N = 40; 
    *PROB_M = 0.05; 
    *K = 5; 

    if (argc > 1){ 

        *G = atoi(argv[1]); 
    }  

    if (argc > 2){ 

        *N = atoi(argv[2]); 
    }  

    if (argc > 3){ 

        *PROB_M = atof(argv[3]); 
    }  

    if (argc > 4){ 

        *K = atoi(argv[4]); 
    }  

    if (argc > 5) { 

        printf("Hi ha més arguments dels necessaris. Només es faran servir els 4 primers.\n"); 
    } 

} 

 

int calcular_error(int *vector){ 

    int suma, resultat; 

    suma = 0; 
    resultat = 0; 

    for (int i=0; i<NUM_GENS; i++){ 
        suma += vector[i] * (i+1) * (i+1); 
    } 

    resultat = abs(suma -1977); //numero absolut 
    return resultat; 

} 

 

void reservar_taula(int ***taula, int N){ 

    *taula = malloc(N * sizeof(int *)); 
    if(*taula == NULL){ 
        fprintf(stderr, "Error reservar memòria.\n"); 
        exit(EXIT_FAILURE); 
    } 

    for (int i = 0; i < N; i++) { 
        (*taula)[i] = malloc(NUM_GENS * sizeof(int)); 
        if ((*taula)[i] == NULL) { 

            fprintf(stderr, "Error reservar memòria.\n"); 
            exit(EXIT_FAILURE); 
        } 
    } 
} 

 

void inicialitzar_taula(int **taula, int N){ 

    for( int i=0; i<N; i++){ 
        for (int j=0; j<NUM_GENS; j++){ 
            taula[i][j] = rand()%2; //aleatori 0 o 1 
        } 
    } 
} 

 

void alliberar_taula(int **taula, int N) { 
    for (int i = 0; i < N; i++) { 
        free(taula[i]); 
    } 
    free(taula); 
} 

 

void seleccio(int **taula, int **taula_act, int K, int N){  
    int aleatori, millor_pos, millor_error, error;  

    for(int i=0; i<N; i++){ 
        aleatori = rand()%N; //número aleatori fins N 
        millor_pos = aleatori; 
        millor_error = calcular_error(taula[aleatori]); 

        for( int j=0; j<K-1; j++){ 

            aleatori = rand()%N; //número aleatori fins N 
            error = calcular_error(taula[aleatori]); 

            if (error < millor_error){ 

                millor_error = error; 
                millor_pos = aleatori; 
            } 
        } 

        for(int l=0; l<NUM_GENS; l++){ 
            taula_act[i][l] = taula[millor_pos][l]; //copiar el millor cromosoma a la taula de seleccionats 

        } 
    } 
}  

 

 

void encreuament(int **taula, int N){  

    int i, j, aleatori, aux;  
    for(i=0; i<N; i=i+2){  

        aleatori=rand()%NUM_GENS; //número aleatori fins a NUM_GENS 

        for(j=aleatori; j<NUM_GENS; j++){  

            aux=taula[i][j];  
            taula[i][j]=taula[i+1][j];  
            taula[i+1][j]=aux;  

        }  
    }  
}  

 

bool comprovar_probabilitat(int num_o){ 
    bool resultat; 
    int num_r; 
    resultat = false; 
    num_r = rand () % 100; 
    if( num_r < num_o){ //si el número random és menor al número de probabilitat 
        resultat = true;  
    } 
    return resultat; 
} 

 

void mutacio(int **taula, float PROB_M, int N){ 
    int perc; 
    perc = PROB_M *100; 
    for( int i=0; i<N; i++){ 
        for(int j=0; j<NUM_GENS; j++){ 
            if(comprovar_probabilitat(perc)){ //si s'ha de canviar o no 

                if(taula[i][j] == 0){ // 0 --> 1 
                    taula[i][j] = 1; 

                }else{ 
                    taula[i][j] = 0; // 1 --> 0 
                } 
            } 
        } 
    } 
} 

 

void supervivencia(int **taula_ini, int **taula_act, int N){  
    int i, j;  
    for (i=0; i<N; i++){  
        for(j=0; j<NUM_GENS; j++){  
            taula_ini[i][j]=taula_act[i][j];  //copiar taula 
        }  
    } 

}  

 

void print_cromosoma(int **taula, int pos){ 

    for (int i=0; i<NUM_GENS; i++){ 
        printf("%d", taula[pos][i]); 
    } 

} 

 

void trobar_millor_error( int **taula_ini, int *taula_merror, int **taula_mcromosoma, int N, int i){  

    int millor_error, millor_pos, error; 
    millor_error = calcular_error(taula_ini[0]); 
    millor_pos = 0; 

    for (int j=0; j<N; j++){ 
        error = calcular_error(taula_ini[j]); 
        if (error < millor_error){ 
            millor_error = error; 
            millor_pos = j; 
        } 
    } 

    //posem a la taula de millors errors, en la posició de la generació, el millor error d'aquesta 
    taula_merror[i] = millor_error;  

    //copiem a la taula dels millors cromosomes, en la posició de la generació, el millor cromosoma d'aquesta 
    for (int l=0; l<NUM_GENS; l++ ){ 
        taula_mcromosoma[i][l] = taula_ini[millor_pos][l]; 
    } 

    //ensenyem per pantalla el millor cromosoma i el millor error de la generació 
    printf("Generacio: %d; Millor error: %d; Cromosoma: ", i+1 , millor_error); 
    print_cromosoma(taula_mcromosoma, i); 
    printf("\n"); 
}  

 

void trobar_clau(int *taula_merror, int **taula_mcromosoma, int G){ 
    int millor_error, millor_pos, error; 
    millor_error = taula_merror[0]; //inicialitzar el millor error i posició als valors de la posició 0 
    millor_pos = 0;

    for (int i=1; i<G; i++ ){ 
        error = taula_merror[i]; 
        if (error<millor_error){ 
            millor_error = error; 
            millor_pos = i; 
        } 

    } 

    printf("Millor contrasenya: "); 
    print_cromosoma(taula_mcromosoma, millor_pos); 
    printf("; Error: %d; Trobada en %d generacions.\n", millor_error, millor_pos + 1); 

} 

// funció per poder veure la variació entre els crromosomes;

void guardar_taula_fitxer(int **taula, int N, const char *nom_fitxer) {  
    FILE *fitxer = fopen(nom_fitxer, "w");  
    if (fitxer == NULL) {  

        fprintf(stderr, "Error obrint el fitxer per escriure.\n");  
        return;
    }  

    for (int i = 0; i < N; i++) {  
        for (int j = 0; j < NUM_GENS; j++) {

            fprintf(fitxer, "%d", taula[i][j]);  
        }

        fprintf(fitxer, "\n");  // nova línia per a cada cromosoma  
    }  
    fclose(fitxer);  
} 