#include"Grid.h"


int map[GRID_HEIGHT][GRID_WIDTH] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 1, 1},
    {1, 0, 0, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 0, 0, 1, 0, 1, 0, 0, 1},
    {1, 0, 1, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 1, 0, 1, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}};


void CreateGrid(int* TileSizeX, int* TileSizeY, ListWall* head, float* gridVertices, float* gridColor)
{
    int index = 0;
    *TileSizeX = WIDTH / GRID_WIDTH;
    *TileSizeY = HEIGHT / GRID_HEIGHT;
    
    for (int x = 0; x < WIDTH; x += *TileSizeX)
    {
        for (int y = 0; y < HEIGHT; y += *TileSizeY)
        {
            float xS[6] = {x, x, x + *TileSizeX - 5, x, x + *TileSizeX - 5, x + *TileSizeX - 5};
            float yS[6] = {y, y + *TileSizeY - 5, y + *TileSizeY - 5, y, y, y + *TileSizeY - 5};
            switch (map[(y / *TileSizeY)][(x / *TileSizeX)])
            {
            case 0:
                // Create floor
                printf("Floor at x: %i y: %i\n", x, y);

                for (int i = 0; i < 6; i++)
                {
                    gridColor[index] = 0.0f;
                    gridVertices[index++] = ConvertToOpenGLX(xS[i], WIDTH);
                    gridColor[index] = 0.0f;
                    gridVertices[index++] = ConvertToOpenGLY(yS[i], HEIGHT);
                    gridColor[index] = 0.0f;
                    gridVertices[index] = 0.0f;
                    if (index + 1 <= 3 * 6 * GRID_HEIGHT * GRID_WIDTH)
                        index++;
                    else
                        break;
                }
                break;

            case 1:
                // Create Wall
                printf("Wall at x: %i y: %i\n", x, y);
                Vector2 *lPos = (Vector2 *)malloc(sizeof(Vector2));
                lPos->X = x;
                lPos->Y = y;

                Vector2 *lSize = (Vector2 *)malloc(sizeof(Vector2));
                lSize->X = x + *TileSizeX;
                lSize->Y = y + *TileSizeY;

                Wall *lWall = (Wall *)malloc(sizeof(Wall));
                lWall->position = lPos;
                lWall->size = lSize;

                lWall->position->X = x;
                lWall->position->Y = y;
                lWall->size->X = x + *TileSizeX;
                lWall->size->Y = y + *TileSizeY;
                AddAtEndOfListWall(lWall, head);
                for (int i = 0; i < 6; i++)
                {
                    gridColor[index] = 1.0f;
                    gridVertices[index++] = ConvertToOpenGLX(xS[i], WIDTH);
                    gridColor[index] = 1.0f;
                    gridVertices[index++] = ConvertToOpenGLY(yS[i], HEIGHT);
                    gridColor[index] = 1.0f;
                    gridVertices[index] = 0.0f;
                    if (index + 1 <= 3 * 6 * 8 * 10)
                        index++;
                    else
                        break;
                }
                break;
            }
        }
    }
    printf("Grid Create\n");
}

int CheckCollision(ListWall* head, float pPosX, float pPosY)
{
    ListWall *searchNode = head->next;
    while (searchNode->next != NULL)
    {
        if ((*searchNode).VALUE->position->X <= pPosX && (*searchNode).VALUE->size->X >= pPosX && (*searchNode).VALUE->position->Y <= pPosY && (*searchNode).VALUE->size->Y >= pPosY)
        {
            return 1;
        }
        searchNode = searchNode->next;
    }
    return 0;
}

Vector2 *ReturnCollisionPos(ListWall* head, float pPosX, float pPosY)
{
    ListWall *searchNode = head->next;
    while (searchNode->next != NULL)
    {
        if ((*searchNode).VALUE->position->X <= pPosX && (*searchNode).VALUE->size->X >= pPosX && (*searchNode).VALUE->position->Y <= pPosY && (*searchNode).VALUE->size->Y >= pPosY)
        {
            Wall *lWall = searchNode->VALUE;
            Vector2 *lVector = (Vector2 *)malloc(sizeof(Vector2));
            float distLeft = fabs(pPosX - lWall->position->X);
            float distRight = fabs(lWall->size->X - pPosX);
            float distTop = fabs(pPosY - lWall->position->Y);
            float distBottom = fabs(lWall->size->Y - pPosY);

            float minDist = distLeft;
            lVector->X = lWall->position->X;
            lVector->Y = pPosY;
            if (distTop < minDist)
            {
                lVector->X = pPosX;
                lVector->Y = lWall->position->Y;
            }
            if (distBottom < minDist)
            {
                lVector->X = pPosX;
                lVector->Y = lWall->size->Y;
            }
            if (distRight < minDist)
            {
                lVector->X = lWall->size->X;
                lVector->Y = pPosY;
            }
            return lVector;
        }
        searchNode = searchNode->next;
    }
    return NULL;
}