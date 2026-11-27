#include"Grid.h"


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
