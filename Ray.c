#include "Ray.h"
#include <stdlib.h>

void DrawRays(Player *p, ListWall* headWall, Ray** rays, float* RayVertices, unsigned int *VAO_Ray, unsigned int *VBO_RayVertices, unsigned int *VBO_Color)
{
    float startAngle = p->angle - FOV / 2;
    float finishAngle = p->angle + FOV / 2;
    float diffAngle = (FOV) / NUMBER_OF_RAYS;
    for (int i = 0, j = 0; i < NUMBER_OF_RAYS; i++, j += 6)
    {
        float angle = startAngle + diffAngle * i;
        RayVertices[j] = p->positionInOpenGLCoord.X;
        RayVertices[j + 1] = p->positionInOpenGLCoord.Y;
        RayVertices[j + 2] = 0.0f;
        float x = p->position.X;
        float y = p->position.Y;
        int iteration = 0;
        int distance = 1;

        Vector2 *lVector = NULL;
        while (lVector == NULL && iteration < (8 * 10 * 20 / distance))
        {
            lVector = ReturnCollisionPos(headWall, x, y);
            iteration++;
            x += distance * cos(angle);
            y -= distance * sin(angle);
        }

        RayVertices[j + 3] = ConvertToOpenGLX(x, WIDTH);
        RayVertices[j + 4] = ConvertToOpenGLY(y, HEIGHT);
        RayVertices[j + 5] = 0.0f;

        rays[i]->pointA->X = p->position.X;
        rays[i]->pointA->Y = p->position.Y;
        rays[i]->norme = CalculRayDistance(p->position.X, p->position.Y, x, y, angle, p->angle);
        rays[i]->rayAngle = angle;
        if (lVector != NULL)
        {
            free(rays[i]->pointB);
            rays[i]->pointB = lVector;
        }
        else
        {
            rays[i]->pointB->X = x;
            rays[i]->pointB->Y = y;
        }
    }

    glBindVertexArray(*VAO_Ray);
    glBindBuffer(GL_ARRAY_BUFFER, *VBO_RayVertices);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(float) * NUMBER_OF_RAYS * 6, RayVertices);
}


void freeRays(Ray *rays[], int arrSize)
{
    for (int i = 0; i < arrSize; i++)
    {
        free(rays[i]->pointA);
        free(rays[i]->pointB);
        free(rays[i]);
    }
}