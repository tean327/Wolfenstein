#ifndef PLAYER_H_
#define PLAYER_H_

#include <stdio.h>
#include <stdlib.h>
#include "UtilFuncs.h"
#include"Grid.h"

#define PLAYER_SIZE 20
#define PLAYER_ORIGINAL_POS_X 620
#define PLAYER_ORIGINAL_POS_Y 410

typedef struct
{
    Vector2 position;
    Vector2 positionInOpenGLCoord;
    float angle;
    int speed;
    int pv;
} Player;

Player *CreatePlayer(int speed, int pv);
int Shoot(Player *player, ListEnnemy **ennemyNode, GLFWwindow *window2D, GLFWwindow *window3D);
void PlayerProcess(Player *p, GLFWwindow* window, GLFWwindow* window3D, float deltaTime, ListWall* head, Vector2* origin, Vector2* lastMousePos, Vector2* mousePos, float mouseSpeed, float* model, unsigned int loc);
void RotatePlayer(Player *p, GLFWwindow* window, GLFWwindow* window3D, Vector2* origin, Vector2* lastMousePos, Vector2* mousePos, float mouseSpeed, float deltaTime, float* model);
#endif