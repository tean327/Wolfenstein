#ifndef GRID_H_
#define GRID_H_

#include"LinkedList.h"

typedef struct 
{
    GLfloat gridVertices[3 * 6 * GRID_HEIGHT * GRID_WIDTH];
    GLfloat gridColor[3 * 6 * GRID_HEIGHT * GRID_WIDTH];
    Vector2 tileSize;
} Grid;

void CreateGrid(int* TileSizeX, int* TileSizeY, ListWall* head, float* gridVertices, float* gridColor);
int CheckCollision(ListWall* head, float pPosX, float pPosY);
Vector2 *ReturnCollisionPos(ListWall* head, float pPosX, float pPosY);

#endif