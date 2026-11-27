#include"EnnemyFuncs.h"

void KillEnnemy(ListEnnemy** node, GLFWwindow *window2D, GLFWwindow *window3D)
{
    (*node)->previous->next = (*node)->next;
    if((*node)->next)
        (*node)->next->previous = (*node)->previous;
    FreeEnnemy(&(*node)->VALUE, window2D, window3D);
    free(*node);
}

int CreateEnnemy3DVertices(Ennemy *ennemy, Ray **rays, int playerPosX, int playerPosY, float playerAngle)
{
    if (!ennemy)
        return 0;

    int vertexcount = 0;

    float projPlaneDist = (WIDTH / 2.0f) / tanf(FOV / 2.0f);
    float zoom = 0.02f;

    float spriteX = (ennemy->position->X + ennemy->size->X) / 2.0f;
    float spriteY = (ennemy->position->Y + ennemy->size->Y) / 2.0f;

    float dx = spriteX - playerPosX;
    float dy = spriteY - playerPosY;
    float dist = sqrtf(dx * dx + dy * dy);

    float spriteAngle = atan2f(-dy, dx);
    float relAngle = spriteAngle - playerAngle;

    while (relAngle > (float)PI)
        relAngle -= 2.0f * (float)PI;
    while (relAngle < -(float)PI)
        relAngle += 2.0f * (float)PI;

    if (fabsf(relAngle) > (FOV / 2.0f))
        return 0;

    float perpDist = dist * cosf(relAngle);
    if (perpDist < 20.0f)
        perpDist = 20.0f;

    float spriteScreenX = WIDTH * (relAngle + FOV / 2.0f) / FOV;

    if (perpDist * zoom <= 0.1f)
        return 0; 
    float spriteHeight = projPlaneDist / (perpDist * zoom);
    float spriteWidth = spriteHeight;

    float xLeft = spriteScreenX - spriteWidth / 2.0f;
    float xRight = spriteScreenX + spriteWidth / 2.0f;
    float yTop = HEIGHT / 2.0f - spriteHeight / 2.0f;
    float yBottom = yTop + spriteHeight;

    int colStart = (int)floorf(xLeft * NUMBER_OF_RAYS / WIDTH);
    int colEnd = (int)ceilf(xRight * NUMBER_OF_RAYS / WIDTH);
    if (colStart < 0)
        colStart = 0;
    if (colEnd >= NUMBER_OF_RAYS)
        colEnd = NUMBER_OF_RAYS - 1;

    for (int col = colStart; col <= colEnd; col++)
    {
        if (perpDist >= rays[col]->norme)
            continue;

        float colXLeft = fmaxf(xLeft, (float)WIDTH * col / NUMBER_OF_RAYS);
        float colXRight = fminf(xRight, (float)WIDTH * (col + 1) / NUMBER_OF_RAYS);
        if (colXRight <= colXLeft)
            continue;

        int j = vertexcount * 3;

        float xS[6] = {colXLeft, colXLeft, colXRight, colXLeft, colXRight, colXRight};
        float yS[6] = {yTop, yBottom, yBottom, yTop, yTop, yBottom};

        for (int v = 0; v < 6; v++)
        {
            ennemy->vertices3D[j + v * 3 + 0] = ConvertToOpenGLX(xS[v], WIDTH);
            ennemy->vertices3D[j + v * 3 + 1] = ConvertToOpenGLY(yS[v], HEIGHT);
            ennemy->vertices3D[j + v * 3 + 2] = 0.0f;

            ennemy->UV3D[j + v * 3 + 0] = 1.0f;
            ennemy->UV3D[j + v * 3 + 1] = 0.0f;
            ennemy->UV3D[j + v * 3 + 2] = 0.0f;
        }

        vertexcount += 6;
    }

    if (vertexcount > 0)
    {
        glBindBuffer(GL_ARRAY_BUFFER, ennemy->VBOvert3D);
        glBufferData(GL_ARRAY_BUFFER, vertexcount * 3 * sizeof(GLfloat),ennemy->vertices3D, GL_DYNAMIC_DRAW);

        glBindBuffer(GL_ARRAY_BUFFER, ennemy->VBO_UV3D);
        glBufferData(GL_ARRAY_BUFFER, vertexcount * 3 * sizeof(GLfloat),ennemy->UV3D, GL_DYNAMIC_DRAW);
    }

    return vertexcount;
}


void Draw2DEnnemies(ListEnnemy *ennemyHead)
{
    ListEnnemy *crrnt = ennemyHead->next;
    while(crrnt)
    {
        glBindTexture(GL_TEXTURE_2D, crrnt->VALUE->texture->textureID);
        glUseProgram(crrnt->VALUE->program);
        glBindVertexArray(crrnt->VALUE->VAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);

        crrnt = crrnt->next;
    }
}

void ShootPlayer(Player* p, Ennemy* e)
{
    Vector2 centerOfEnnemy = (Vector2){ e->position->X + ENNEMY_SIZE/2, e->position->Y + ENNEMY_SIZE/2 };
    if(VectorNorm(centerOfEnnemy.X, centerOfEnnemy.Y, p->position.X, p->position.Y)
     <= VectorNorm(centerOfEnnemy.X, centerOfEnnemy.Y, centerOfEnnemy.X + e->distanceDeTir, centerOfEnnemy.Y + e->distanceDeTir)
        && e->timeSinceLastShoot >= 2/*Si ca fait plus de 2 sec qu'il a pas tiré il peut*/)
    {
        printf("%p SHOOT THE PLAYER\n", e);
        p->pv--;
        e->timeSinceLastShoot = 0.;
    }
}