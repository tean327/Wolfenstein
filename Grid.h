#ifndef GRID_H_
#define GRID_H_

#include"LinkedList.h"

void Create3DWalls(unsigned int *VAO_Walls, unsigned int *VBO_Walls, unsigned int *VBO_Color_Walls);
int CheckCollision(ListWall* head, float pPosX, float pPosY);
Vector2 *ReturnCollisionPos(ListWall* head, float pPosX, float pPosY);

#endif