#include"Walls.h"

void Create3DWalls(Ray** rays, unsigned int *VAO_Walls, unsigned int *VBO_Walls, unsigned int *VBO_Color_Walls, GLfloat* Wall3DVert, GLfloat* Wall3DColor, int sizeWall3DVert, int sizeWall3DColor)
{
    float zoom = 0.02f; // the smaller this is the bigger the walls will be
    float projPlaneDist = (WIDTH / 2.0f) / tanf(FOV / 2.0f);

    int index = 0;
    int indexColor = 0;
    for (int i = 0; i < NUMBER_OF_RAYS; i++)
    {

        int xLeft = (int)((float)WIDTH * i / NUMBER_OF_RAYS);
        int xRight = (int)((float)WIDTH * (i + 1) / NUMBER_OF_RAYS);

        float wallHeight = projPlaneDist / (rays[i]->norme * zoom);
        float yTop = HEIGHT / 2 - wallHeight / 2;
        float yBottom = yTop + wallHeight;

        float xS[6] = {
            xLeft, xLeft, xRight,
            xLeft, xRight, xRight};

        float yS[6] = {yTop, yBottom, yBottom, yTop, yTop, yBottom};

         if (i == NUMBER_OF_RAYS / 2)
            fprintf(stderr, "Rays n°%d norme=%f wallHeight=%f yTop=%f xL=%d xR=%d\n",
                i, rays[i]->norme, wallHeight, yTop, xLeft, xRight);   

        for (int j = 0; j < 6; j++)
        {
            Wall3DVert[index++] = ConvertToOpenGLX(xS[j], WIDTH);
            Wall3DVert[index++] = ConvertToOpenGLY(yS[j], HEIGHT);
            Wall3DVert[index++] = 0.0f;

            Wall3DColor[indexColor++] = 1.0f;
            Wall3DColor[indexColor++] = 1.0f;
            Wall3DColor[indexColor++] = 1.0f;
        }
    }

    glBindVertexArray(*VAO_Walls);
    glBindBuffer(GL_ARRAY_BUFFER, *VBO_Walls);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeWall3DVert, Wall3DVert);

    glBindBuffer(GL_ARRAY_BUFFER, *VBO_Color_Walls);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeWall3DColor, Wall3DColor);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

}