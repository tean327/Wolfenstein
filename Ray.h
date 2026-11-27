#ifndef RAY_H_
#define RAY_H_

#include"mathFuncs.h"
#include"Player.h"
#include"Grid.h"

typedef struct nodeRay
{
    Vector2 *pointA;
    Vector2 *pointB;
    float norme;
    float rayAngle;
} Ray;


void DrawRays(Player *p, ListWall* headWall, Ray** rays, float* RayVertices, unsigned int *VAO_Ray, unsigned int *VBO_RayVertices, unsigned int *VBO_Color);
void freeRays(Ray *rays[], int arrSize);

#endif