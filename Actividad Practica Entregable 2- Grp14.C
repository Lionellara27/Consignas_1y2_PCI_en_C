#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define N 20 //Tamaño máximo de las palabras a adivinar


// Prototipos
void menu(int *opcion);
int numAleatorio();
void contDimL(int *dimL, char tablero[N]);
void inicializarPalabra(char palabraSeleccionada[N], char Palabra[N]);
void seleccionarPalabra(char palabraSeleccionada[N], int GuardarNumAletorio, char Palabra1[N], char Palabra2[N], char Palabra3[N], char Palabra4[N], char Palabra5[N]);
void inicializarTablero(int dimL, char letrasAdivinadas[N], char tablero[N]);
void mostrarTablero(int dimL, char letrasAdivinadas[N]);
int palabraCompleta(char tablero[N], char letrasAdivinadas[N]);
void leerLetras(char tablero[N], char letrasAdivinadas[N], int *vidas,int *puntos, int *finJuego, int *qPalabrasAdivinadas);
int contPuntos(int *puntos);
int vidasPerdidas(int *vidas);
void mostrarStickman(int *vidas, int qPalabrasAdivinadas, int puntos);
void finalizarJuego(int qPalabrasAdivinadas, int puntos);


//Invocacion
int main(){
	int GuardarNumAletorio, dimL=0, opcion,finJuego=0;
	int qPalabrasAdivinadas=0; //Cantidad de palabras adivinadas
	int vidas=6;  //Numero de vidas iniciales
	int puntos=0; //Cantidad de puntos iniciales
	
	
	// Definir palabras
	char Palabra1[N] = {'p', 'r', 'o', 'g', 'r', 'a', 'm', 'a', 'c', 'i', 'o', 'n', '\0'};
	char Palabra2[N] = {'m', 'o', 'd', 'u', 'l', 'a', 'r', 'i', 'z', 'a', 'c', 'i', 'o', 'n', '\0'};
	char Palabra3[N] = {'p', 'u', 'n', 't', 'e', 'r', 'o', 's', '\0'};
	char Palabra4[N] = {'r', 'e', 'g', 'i', 's', 't', 'r', 'o', 's', '\0'};
	char Palabra5[N] = {'p', 'o', 'l', 'y', 'a', '\0'};
	
	char palabraSeleccionada[N]; //Array que contiene la palabra seleccionada
	char letrasAdivinadas[N]={0}; //Array que se va a revelar
	
	printf("\n                              B I E N V E N I D O  A L  J U E G O  D E L  A H O R C A D O\n");
	
	do {
		menu(&opcion);
		srand(time(NULL));
		if (opcion==1){
			GuardarNumAletorio= numAleatorio();
			seleccionarPalabra(palabraSeleccionada, GuardarNumAletorio, Palabra1, Palabra2, Palabra3, Palabra4, Palabra5);
			
			contDimL(&dimL, palabraSeleccionada);
			inicializarTablero(dimL, letrasAdivinadas, palabraSeleccionada);
			printf("\nPresione 0 (cero) para volver al menu\n");
			mostrarTablero(dimL, letrasAdivinadas);
			leerLetras(palabraSeleccionada, letrasAdivinadas, &vidas, &puntos, &finJuego, &qPalabrasAdivinadas);
		} 
		else{
			if(opcion==2){
				finalizarJuego(qPalabrasAdivinadas, puntos);
				finJuego=1;
			}
		}
	}while ((vidas>0) && (!finJuego));
	
	return 0;
}	
	
	
// Implementaciones de los prototipos
void menu(int *opcion){
	printf("\n                                      ****************MENU*******************\n");
	printf("                                      *                                     *\n");
	printf("                                      *          1- Jugar                   *\n");
	printf("                                      *          2- Salir del juego         *\n");
	printf("                                      *                                     *\n");
	printf("                                      ***************************************\n");
	printf("\nSeleccione una opcion: ");
	scanf("%d", opcion);
}
	
int numAleatorio(){
	return rand()%5+1;
}
	
void contDimL(int *dimL, char tablero[N]){
	*dimL=0;
	int i = 0;
	while (tablero[i] !='\0'){
		*dimL= *dimL+1;
		i=i+1;
	}
}
	
void inicializarPalabra(char palabraSeleccionada[N], char Palabra[N]){
	for (int i = 0; i < N; i++){ 
		palabraSeleccionada[i] = Palabra[i];
	}
}
	
void seleccionarPalabra(char palabraSeleccionada[N], int GuardarNumAletorio, char Palabra1[N], char Palabra2[N], char Palabra3[N], char Palabra4[N], char Palabra5[N]){
	switch (GuardarNumAletorio){
		case 1:{
			inicializarPalabra(palabraSeleccionada, Palabra1);
		}break;
			
		case 2:{
			inicializarPalabra(palabraSeleccionada, Palabra2);
		}break;
			
		case 3:{
			inicializarPalabra(palabraSeleccionada, Palabra3);
		}break;
			
		case 4:{
			inicializarPalabra(palabraSeleccionada, Palabra4);
		}break;
			
		case 5:{
			inicializarPalabra(palabraSeleccionada, Palabra5);
		}break;
	}
}
	
void inicializarTablero(int dimL, char letrasAdivinadas[N], char tablero[N]){	
	inicializarPalabra(letrasAdivinadas,tablero);
	for (int i=1; i<dimL-1; i++){
		letrasAdivinadas[i] ='-';
	}
}
	
void mostrarTablero(int dimL, char letrasAdivinadas[N]){
	printf("\n                                              ");
	for (int i=0; i<dimL; i++){        	//Muestra en pantalla el Vector auxiliar
		printf(" %c", letrasAdivinadas[i]);
	}
	printf("\n");
}
	
int palabraCompleta(char palabraSeleccionada[N], char letrasAdivinadas[N]){
	for (int i=0; palabraSeleccionada[i] !='\0'; i++) {
		if (palabraSeleccionada[i] != letrasAdivinadas[i]) {
			return 0;
		}
	}
	return 1;
}

void leerLetras(char tablero[N], char letrasAdivinadas[N], int *vidas, int *puntos, int*finJuego, int *qPalabrasAdivinadas){
	char letra=0;
	int completada=0;
	int dimL=0; 
		
	contDimL(&dimL, tablero);
		
	do {
		printf("\nIngrese una letra: ");
		scanf(" %c", &letra);
		printf("\n");
			
		if (letra !='0'){      //Para finalizar el juego
			int encontrada=0;
			for (int i=0; i<dimL; i++){
				if (tablero[i] == letra) {
					letrasAdivinadas[i]=letra;
					encontrada=1;
				}
			}
			if (encontrada){
				mostrarTablero(dimL, letrasAdivinadas);
				if (palabraCompleta(tablero, letrasAdivinadas)) {
					printf("\n                          ¡F E L I C I D A D E S, A D I V I N A S T E  L A  P A L A B R A :) !\n");
					completada = 1;
					*qPalabrasAdivinadas=*qPalabrasAdivinadas+1;
					*vidas=6;
					int acumulador= contPuntos(puntos);
					printf ("\nPuntos ganados: %d \n", acumulador);
					printf("\n*********************************************¿Comenzar otra partida?*************************************************\n");
				}
			} 
			else{
				printf("\nLetra %c no encontrada, intente de nuevo.\n", letra);
				mostrarTablero(dimL, letrasAdivinadas);
				printf("\n");
				mostrarStickman(vidas, *qPalabrasAdivinadas, *puntos);
				if (*vidas>0){
					printf("\nVidas restantes: %d\n", *vidas);
				}
				if (*vidas == 0) {
					*finJuego = 1;
					completada = 1;
				}
			}
		}
		else{
			printf("\n*********************************************¿Abandonar el juego?***********************************************************\n");
			completada = 1;  // Para finalizar el bucle
		}
	}while (!completada);
}
	
int contPuntos(int *puntos){
	*puntos=*puntos+10;
	return(*puntos);
}

int vidasPerdidas(int *vidas){
	*vidas=*vidas-1;
	return(*vidas);
}

void mostrarStickman(int *vidas, int qPalabrasAdivinadas, int puntos){
	int Vidas= vidasPerdidas(vidas);
	switch (Vidas){
		case 5:{
			printf("\n                                                         O   \n");
		}break;
			
		case 4:{
			printf("\n                                                         O   \n");
			printf("                                                         | \n");
		}break; 
			
		case 3:{
			printf("\n                                                         O   \n");
			printf("                                                        /| \n");
		}break;
			
		case 2:{
			printf("\n                                                         O   \n");
			printf("                                                        /|\\ \n");	
		}break;
			
		case 1:{
			printf("\n                                                         O   \n");
			printf("                                                        /|\\ \n");
			printf("                                                        / \n");
		}break;
			
		case 0:{
			printf("\n                                                         O   \n");
			printf("                                                        /|\\ \n");
			printf("                                                        / \\ \n");
			printf("\n                                      ...T E  Q U E D A S T E  S I N  V I D A S ...\n");
			finalizarJuego(qPalabrasAdivinadas, puntos);
		}break;
	}
}
void finalizarJuego(int qpalabrasAdivinadas, int puntos){
	printf("\n                                         E L  J U E G O  H A  F I N A L I Z A D O\n");
	printf("\n                                      ¡ G R A C I A S  P O R  P A R T I C I P A R !\n");
	printf("\n***************************************\n");
	printf("*                                     *\n");
	printf("*  Total de palabras adivinadas: %d    *\n",qpalabrasAdivinadas);
	printf("*  Total de puntos obtenidos: %d      *\n", puntos);
	printf("*                                     *\n");
	printf("***************************************\n");
}
