#include <stdio.h>
#include <math.h>
#include <windows.h> //Exclusive for windows
#include "scanKey.h"

//Macros
#define ANCHO 100 //It's the width
#define ALTO 30
#define MAP_F 10 //You can put 10 or 12
#define MAP_C 10
#define FOV 1.0472f //It's pi/3


//I put 1 for the wall
int map[MAP_F][MAP_C] ={{1,1,1,1,1,1,1,1,1,1},
                        {1,0,1,0,0,0,0,0,0,1},
                        {1,0,1,0,0,0,0,0,0,1},
                        {1,0,1,1,1,1,1,0,0,1},
                        {1,0,0,0,0,0,1,0,0,1},
                        {1,0,0,0,0,0,1,0,0,1},
                        {1,0,0,0,0,0,1,0,0,1},
                        {1,0,0,0,0,0,1,0,0,1},
                        {1,0,0,0,0,0,0,0,0,1},
                        {1,1,1,1,1,1,1,1,1,1}
                        };

//Headers of the fonctions
int entryProcess(float *posX, float *posY, float *angle);
//leerTecla(void); is from scanKey,h
void showMap(float *posX, float *posY);
void rayCast(float *posX, float *posY, float *angle);

int main(void){
    float posX = 2.5f;
    float posY = 5.5f;
    float angle = 0.0f;
    do{
        if(entryProcess(&posX, &posY, &angle)){
            rayCast(&posX, &posY, &angle);
            //If u want to put the map, put it here
        }
        Sleep(30); //Thanks zeditor <3

    }while(1);
    return 0;
}

//===========================================================
//                         Show Map
//===========================================================

void showMap(float *posX, float *posY){
    printf("\033[1;1H"); //I always have this problem, Zed dont know stdio.h
    for (int i = 0; i < MAP_F; i++) {
        for (int j = 0; j < MAP_C; j++){
            if(i == (int)*posX && j == (int)*posY){
                printf("P "); //P reveal your position
            }else if(map[i][j] == 1){
                printf("# "); //Walls
            }else{
                printf(". "); //Empty cases
            }
        }
        printf("\n"); //For enter in the next line
    }
}

//===========================================================
//                         Keyboard
//===========================================================

//It's a boolean expression
int entryProcess(float *posX, float *posY, float *angle){
    char key = leerTecla();
    if(key == 0){
        return 0;
    }
    if(key == 'a'){
        *angle += -0.15f;
    }

    if(key == 'd'){
        *angle += 0.15f;
    }

    if(key == 'w'){
        float nx = *posX + cosf(*angle) * 0.25f; //Another zed, thanks
        float ny = *posY + sinf(*angle) * 0.25f;
        if(map[(int)ny][(int)nx] == 0){
            *posX = nx;
            *posY = ny;
        }
    }

    if(key == 's'){
        float nx = *posX - cosf(*angle) * 0.25f; //Another zed, thanks
        float ny = *posY - sinf(*angle) * 0.25f;
        if(map[(int)ny][(int)nx] == 0){
            *posX = nx;
            *posY = ny;
        }
    }

    return 1; //WASD wasn't pressed, so return false
}

//===========================================================
//                         RayCast
//===========================================================

void rayCast(float *posX, float *posY, float *angle){
    char screen[ALTO][ANCHO];
    for (int i = 0; i < ANCHO; i++) {
        float angleRay = (*angle - FOV / 2.0f) + ((float)i / (float)ANCHO) * FOV;
        float distance = 0.0f;
        int colision = 0; //Boolean Expression
        float dx = cosf(angleRay);
        float dy = sinf(angleRay);
        while(!colision && distance < 16.0f){
            distance += 0.05f;
            int testX = (int)(*posX + dx * distance);
            int testY = (int)(*posY + dy * distance);

            if(testX < 0 || testX >= MAP_C || testY < 0 || testY >= MAP_F){
                colision = 1;
                distance = 16.0f;
            }else if(map[testY][testX] > 0){
                colision = 1;
            }
        }

        //To make sure to dont get the eye fish we will do this
        float distCorrect = distance * cosf(angleRay - *angle);
        if(distCorrect < 0.1f){
            distCorrect = 0.1f;
        }

        int maxWallHigh = (int)((float) ALTO / distCorrect);
        //Now we will draw our POV
        int ceilling = (ALTO / 2) - (maxWallHigh/2);
        int floor = (ALTO / 2) + (maxWallHigh/2);

        //Now the output
        char shade;
        if(distCorrect <= 2.5f){
            shade = '#'; //When it's near of the player
        }else if(distCorrect <= 5.0f){
            shade = '+'; //Pretty near
        }else if(distCorrect <= 9.0f){
            shade = ':'; //Lil bit far
        }else{
            shade = '.'; //Far
        }
        for (int j = 0; j < ALTO; j++) {
            if(j < ceilling){
                screen[j][i] = ' ';
            }else if(j >= ceilling && j <= floor){
                screen[j][i] = shade;
            }else{
                screen[j][i] = '_';
            }
        }
    }
    printf("\033[H");
    for (int x = 0; x < ALTO; x++) {
        for (int y = 0; y < ANCHO; y++) {
            putchar(screen[x][y]); //Thanks zed for this x92193
        }
        printf("\n");
    }
}
