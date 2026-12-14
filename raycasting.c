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
void lanzarRayos(float *posX, float *posY, float *angulo);



int main(void){
	float posX = 2.5f;
	float posY = 5.5f;
	float angulo = 0.0f;
	while(1){
		if(procesarEntrada(&posX, &posY, &angulo)){
		    lanzarRayos(&posX, &posY, &angulo);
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

	//En función de la tecla tocada, avanzamos, retrocedemos o giramos hacia la derecha o izquierda(la camara)
	//Las formuulas las encontre en google(se me da mal el circulo trigonometrico)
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


//===============================================================
//                         Motor gráfico
//===============================================================

void lanzarRayos(float *posX, float *posY, float *angulo){
    char pantalla[ALTO][ANCHO];
    for(int i = 0; i < ANCHO; i++){
        float anguloRayo = (*angulo - FOV / 2.0f) + ((float)i / (float)ANCHO) * FOV;
        float distancia = 0.0f;
        int choco = 0; //Boolean variable
        float rayDirX = cosf(anguloRayo);
        float rayDirY = sinf(anguloRayo);
        while(!choco && distancia < 16.0f){ //Distancia maxima de vision ya que sqrt(10*10)environ 14, ponemos 16
            distancia += 0.05f;
            int testX = (int)(*posX + rayDirX * distancia);
            int testY = (int)(*posY + rayDirY * distancia);

            if(testX < 0 || testX >= MAPA_C || testY < 0 || testY >=MAPA_F){
                choco = 1;
                distancia = 16.0f;
            }else if(mapa[testY][testX] > 0){
                choco = 1;
            }
        }
        float distCorregida = distancia * cosf(anguloRayo - *angulo);
        if(distCorregida < 0.1f){
            distCorregida = 0.1f;
        }
        int alturaMuro = (int)((float) ALTO / distCorregida);
        //Para pintar el techo y el suelo
        int techo = (ALTO / 2) - (alturaMuro/2);
        int suelo = (ALTO/2) + (alturaMuro/2);

        //To print on the terminal
        char sombra;
        if(distCorregida <= 2.5f){
            sombra = '#'; //Near
        }else if(distCorregida <= 5.0f){
            sombra = '+'; //Not near, not far
        }else if(distCorregida <= 9.0f){
            sombra = ':'; //Lil bit far
        }else{
            sombra = '.'; //Too far
        }
        for(int j = 0; j < ALTO; j++){
            if(j < techo){
                pantalla[j][i] = ' ';
            }else if(j >=techo && j <=suelo){
                pantalla[j][i] = sombra;
            }else{
                pantalla[j][i] = '.';
            }
        }
     }
    printf("\033[H");
    for(int i = 0; i < ALTO; i++){
        for (int j = 0; j < ANCHO; j++) {
            putchar(pantalla[i][j]);
        }
        putchar('\n');
    }
}
