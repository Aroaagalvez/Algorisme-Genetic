#include <stdbool.h> 
#define NUM_GENS 30 

void llegir_parametres(int argc, char *argv[], int *G, int *N, float *PROB_M, int *K); 
int calcular_error(int *vector); 
void reservar_taula(int ***taula, int N); 
void inicialitzar_taula(int **taula, int N); 
void alliberar_taula(int **taula, int N); 
void seleccio(int **taula, int **taula_act, int K, int N); 
bool comprovar_probabilitat(int num_o); 
void mutacio(int **taula, float PROB_M, int N); 
void encreuament(int **taula, int N); 
void supervivencia(int **taula_ini, int **taula_act, int N); 
void print_cromosoma(int **taula, int pos); 
void trobar_millor_error( int **taula_ini, int *taula_merror, int **taula_mcromosoma, int N, int i); 
void trobar_clau(int *taula_merror, int **taula_mcromosoma, int G); 

// 

void guardar_taula_fitxer(int **taula, int N, const char *nom_fitxer); 

 