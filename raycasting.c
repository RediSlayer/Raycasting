#include <stdio.h>
#include <math.h>
#include <conio.h>
#include <windows.h>

//Macros
#define ANCHO 100
#define ALTO 30
#define MAPA_F 10
#define MAPA_C 10
#define FOV 1.0472f //pi/3

int mapa[MAPA_F][MAPA_C]={
			  {1,1,1,1,1,1,1,1,1,1},
			  {1,0,0,1,0,0,0,0,0,1},
			  {1,0,0,1,0,0,0,0,0,1},
			  {1,0,0,1,0,0,0,0,0,1},
			  {1,0,1,1,0,0,0,0,0,1},
			  {1,0,0,0,0,0,0,0,0,1},
			  {1,0,0,0,0,0,0,0,0,1},
			  {1,0,0,0,0,0,0,0,0,1},
			  {1,0,0,0,0,0,0,0,0,1},
			  {1,1,1,1,1,1,1,1,1,1}
			};

//Cabecera de las funciones
int procesarEntrada(float *posX, float *posY, float *angulo);
char leerTecla(void);
void imprimirMatriz(float *posX, float *posY);


int main(void){
	float posX = 2.5f;
	float posY = 5.5f;
	float angulo = 0.0f;
	printf("\033[2J");
	while(1){
		if(procesarEntrada(&posX, &posY, &angulo)){
			imprimirMatriz(&posX, &posY);
			printf("Angulo: %f ", angulo);
		}
		Sleep(50);
	}
	return 0;
}

//===========================================================
//                       Imprimir matriz
//===========================================================
void imprimirMatriz(float *posX, float *posY){
	printf("\033[H");
	for (int i = 0; i < MAPA_F; i++) {
		for (int j = 0; j < MAPA_C; j++) {
			if (i == (int)*posY && j == (int)*posX) {
				printf("P "); // Aquí estás tú
			} else if (mapa[i][j] == 1) {
				printf("# "); // Pared
			} else {
				printf(". "); // Suelo libre
			}
		}
    printf("\n");
	}
}


//===========================================================
//                 Controlador del teclado
//===========================================================

//Boolean
int procesarEntrada(float *posX, float *posY, float *angulo){
	char tecla = leerTecla();
	//Si no se toco ninguna tecla
	if(tecla == 0){ return 0;}
	
	//En función de la tecla tocada, avanzamos, retrocedemos o giramos hacia la derecha o izquierda, las formuulas las encontre en google(se me da mal el circulo trigonometrico)
	if(tecla == 'a'){
		*angulo -= 0.15f;
	}
	if(tecla == 'd'){
		*angulo += 0.15f;
	}
	if(tecla == 'w'){
		float nx = *posX + cosf(*angulo) * 0.25f;
		float ny = *posY + sinf(*angulo) * 0.25f;
		if (mapa[(int)ny][(int)nx] == 0) {
			*posX = nx;
			*posY = ny;
		}
	}
	if(tecla == 's'){
		float nx = *posX - cosf(*angulo) * 0.25f;
		float ny = *posY - sinf(*angulo) * 0.25f;
		if (mapa[(int)ny][(int)nx] == 0) {
			*posX = nx;
			*posY = ny;
		}
	}
	return 1;
}

char leerTecla(void) {
    if (_kbhit()) {
        return _getch();
    }
    return 0; // No se pulsó nada (se puede devolver 0 en char)
}