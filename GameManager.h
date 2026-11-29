#ifndef GAME_MANAGER_H_
#define GAME_MANAGER_H_

#include "LinkedList.h"
#include "Player.h"
#include "EnnemyFuncs.h"
#include "Walls.h"

//All of the game elements such as the player, ennemies, walls and their VAOS
typedef struct 
{
    Player* player;
    ListEnnemy* ennemyHead;
    ListWall* headWall;
    Ray** rays;
    BMP* playerCrosshair;
    Vector2* origin;
    GLfloat* Wall3DVert;
    GLfloat* Wall3DColor;
    float* modelMat;
    float* RayVertices;
    unsigned int VAO_Walls;
    unsigned int VBO_3D_Vert;
    unsigned int VBO_3D_Color;
    unsigned int VAO_Grid;
    unsigned int VAO_Rays;
    unsigned int VBO_RayVertices;
    unsigned int VBO_RayColor;
    unsigned int VAO_UI;
    unsigned int mvpLocation;
    int gridVertCount;
    int keySpacePreviousState;
} GameState;


//All of the OpenGL environnement element (both windows, programs, etc)
typedef struct 
{
    GLFWwindow* window2D;
    GLFWwindow* window3D;
    GLuint Program;
    GLuint textureProgram;
} GameContext;

typedef struct 
{
    Vector2* lastMousePos;
    Vector2* mousePos;
    float mouseSpeed;
} MouseState;

void UpdateScene(GameState *state, GameContext *context, MouseState *mouse, float dTime);
void RenderScene();

#endif