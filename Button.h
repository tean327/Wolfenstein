#ifndef BUTTON_H_
#define BUTTON_H_

#include"mathFuncs.h"
#include"FileLoader.h"
#include"LinkedList.h"
#include "Librairies/include/GLFW/glfw3.h"
#include"Librairies/include/glad/glad.h"

typedef struct 
{
    void (*onClick)();
    BMP* texture;
    GLfloat vert[18];
    GLfloat uv[12];
    Vector2 position;
    Vector2 size;
    unsigned int VBOvert;
    unsigned int VBO_UV;
    unsigned int VAO;
    GLuint program;
} Button;

typedef Button* ButtonPtr;
DEFINE_LIST(ButtonPtr)

Button* CreateButton(void (*onClickFunc)(), const char* textureFileName, int posX, int posY, int sizeX, int sizeY, int height, int width, GLuint pProgram);
void DrawButton(Button* btn);
void ButtonProcess(Button* btn, GLFWwindow* window3D, Vector2* mousePos);
void HandlePress(Button* btn, GLFWwindow* window3D, Vector2* mousePos);
void DestroyButton(Button** btn);
void Button1OnClick();
#endif