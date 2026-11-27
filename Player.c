#include "Player.h"

Player *CreatePlayer(int speed, int pv)
{
    Player *player = (Player *)malloc(sizeof(Player));
    if (!player)
    {
        printf("Unable to allocate memory for player\n");
        exit(2);
    }

    player->speed = speed;
    player->pv = pv;
    player->position.X = PLAYER_ORIGINAL_POS_X;
    player->position.Y = PLAYER_ORIGINAL_POS_Y;
    player->angle = 2 * PI;
    return player;
}

int Shoot(Player *player, ListEnnemy **ennemyNode, GLFWwindow *window2D, GLFWwindow *window3D)
{
    printf("Piou Piou\n");  
    float x, y;
    x = player->position.X;
    y = player->position.Y;
    float distance = 2;

    Ennemy* ennemy = (*ennemyNode)->VALUE;

    int hasTouch = 0;
    while (hasTouch == 0 && IsInsideWindow(x, y, 800, 1200) != 0)
    {
        if (x >= ennemy->position->X && x <= ennemy->size->X && y >= ennemy->position->Y && y <= ennemy->size->Y)
        {
            hasTouch = 1;
            if (--ennemy->pv <= 0)
            {
                (*ennemyNode)->previous->next = (*ennemyNode)->next;
                if((*ennemyNode)->next)
                    (*ennemyNode)->next->previous = (*ennemyNode)->previous;

                FreeEnnemy(&ennemy, window2D, window3D);

                free(*ennemyNode);
                return 1;
            }
            break;
        }
        x += distance * cos(player->angle);
        y -= distance * sin(player->angle);
    }
    return 0;
}

void PlayerProcess(Player *p, GLFWwindow* window, GLFWwindow* window3D, float deltaTime, ListWall* head, Vector2* origin, Vector2* lastMousePos, Vector2* mousePos, float mouseSpeed, float* model, unsigned int loc)
{
    if (KeyPressed(GLFW_KEY_W, window, window3D) && CheckCollision(head, p->position.X + PLAYER_SIZE + cos(p->angle) * deltaTime * p->speed, p->position.Y + sin(p->angle) * deltaTime * p->speed) == 0)
    {
        p->position.X += cos(p->angle) * deltaTime * p->speed;
        p->position.Y -= sin(p->angle) * deltaTime * p->speed;
    }
    if (KeyPressed(GLFW_KEY_S, window, window3D) && CheckCollision(head, p->position.X  - cos(p->angle) * deltaTime * p->speed, p->position.Y - sin(p->angle) * deltaTime * p->speed) == 0)
    {
        p->position.X  -= cos(p->angle) * deltaTime * p->speed;
        p->position.Y += sin(p->angle) * deltaTime * p->speed;
    }
    if (KeyPressed(GLFW_KEY_D, window, window3D) && CheckCollision(head, p->position.X  + sin(p->angle) * deltaTime * p->speed, p->position.Y + PLAYER_SIZE - cos(p->angle) * deltaTime * p->speed) == 0)
    {
        p->position.X  -= sin(p->angle) * deltaTime * p->speed;
        p->position.Y -= cos(p->angle) * deltaTime * p->speed;
    }
    if (KeyPressed(GLFW_KEY_A, window, window3D) && CheckCollision(head, p->position.X  - sin(p->angle) * deltaTime * p->speed, p->position.Y + cos(p->angle) * deltaTime * p->speed) == 0)
    {
        p->position.X  += sin(p->angle) * deltaTime * p->speed;
        p->position.Y += cos(p->angle) * deltaTime * p->speed;
    }

    // Reset if the player is locked somewhere
    if (KeyPressed(GLFW_KEY_F, window, window3D))
    {
        p->position.X = WIDTH / 2;
        p->position.Y = HEIGHT / 2;
        p->angle = 0;
    }

    p->positionInOpenGLCoord.X = ConvertToOpenGLX(p->position.X, WIDTH);
    p->positionInOpenGLCoord.Y = ConvertToOpenGLY(p->position.Y, HEIGHT);

    MultiplyMatriceToVector(model, &p->positionInOpenGLCoord);

    RotatePlayer(p, window, window3D, origin, lastMousePos, mousePos, mouseSpeed, deltaTime, model);

    glUniformMatrix4fv(loc, 1, GL_FALSE, model);
}

void RotatePlayer(Player *p, GLFWwindow* window, GLFWwindow* window3D, Vector2* origin, Vector2* lastMousePos, Vector2* mousePos, float mouseSpeed, float deltaTime, float* model)
{
    if (KeyPressed(GLFW_KEY_LEFT, window, window3D))
        p->angle -= deltaTime;
    if (KeyPressed(GLFW_KEY_RIGHT, window, window3D))
        p->angle += deltaTime;

    lastMousePos->X = mousePos->X;
    lastMousePos->Y = mousePos->Y;
    glfwGetCursorPos(window, (double *)&mousePos->X, (double *)&mousePos->Y);
    if (IsMouseMoving(*lastMousePos, *mousePos) == 1)
        mouseSpeed = 0.0f;
    else
        mouseSpeed = 0.01f;
    p->angle += mouseSpeed * deltaTime * (float)(WIDTH / 2 - ((*mousePos).X));

    if (p->angle > 2 * PI)
        p->angle = 0;
    if (p->angle < 0)
        p->angle = 2 * PI;

    float rotationMatrice[16] = {
        cos(p->angle), -sin(p->angle), 0, 0,
        sin(p->angle), cos(p->angle), 0, 0,
        0, 0, 1, 0,
        0, 0, 0, 1};

    MultiplyMatriceToVector(model, origin);
    MultiplyMatrices(model, model, rotationMatrice);
    float toPlayer[16];
    MultiplyMatriceToVector(toPlayer, &p->positionInOpenGLCoord);
    MultiplyMatrices(model, model, toPlayer);
}
