#ifndef WALLS_H_
#define WALLS_H_

#include"Ray.h"

void Create3DWalls(Ray** rays, unsigned int *VAO_Walls, unsigned int *VBO_Walls, unsigned int *VBO_Color_Walls, GLfloat* Wall3DVert, GLfloat* Wall3DColor, int sizeWall3DVert, int sizeWall3DColor);

#endif