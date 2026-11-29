#include"Button.h"
#include<stdlib.h>


Button* CreateButton(void (*onClickFunc)(), const char* textureFileName, int posX, int posY, int sizeX, int sizeY, int height, int width, GLuint pProgram)
{
    Button* btn = (Button*)malloc(sizeof(Button));
    if(!btn)
        return NULL;

    btn->texture = LoadBMP((char*)textureFileName);
    if(!btn->texture)
    {
        free(btn);
        return NULL;
    }

    btn->onClick = onClickFunc;

    btn->position.X = posX;
    btn->position.Y = posY;
    btn->size.X = sizeX;
    btn->size.Y = sizeY;

    GLfloat vertices[18] = {
        ConvertToOpenGLX(btn->position.X, width), ConvertToOpenGLY(btn->position.Y, height), 0.0f,
        ConvertToOpenGLX(btn->position.X, width), ConvertToOpenGLY(btn->size.Y, height), 0.0f,
        ConvertToOpenGLX(btn->size.X, width), ConvertToOpenGLY(btn->size.Y, height), 0.0f,
        ConvertToOpenGLX(btn->position.X, width), ConvertToOpenGLY(btn->position.Y, height), 0.0f,
        ConvertToOpenGLX(btn->size.X, width), ConvertToOpenGLY(btn->position.Y, height), 0.0f,
        ConvertToOpenGLX(btn->size.X, width), ConvertToOpenGLY(btn->size.Y, height), 0.0f
    };

    for(int i = 0; i < 18; i++)
        btn->vert[i] = vertices[i];

    GLfloat UV[6 * 2] = {
    0.0f, 1.0f,
    1.0f, 1.0f,
    1.0f, 0.0f,
    1.0f, 0.0f,
    0.0f, 0.0f,
    0.0f, 1.0f};

    for(int i = 0; i < 12; i++)
        btn->uv[i] = UV[i];

    btn->program = pProgram;

    glUseProgram(pProgram);
    glGenVertexArrays(1, &btn->VAO);
    glBindVertexArray(btn->VAO);

    glGenBuffers(1, &btn->VBOvert);
    glBindBuffer(GL_ARRAY_BUFFER, btn->VBOvert);
    glBufferData(GL_ARRAY_BUFFER, 18 * sizeof(GLfloat), btn->vert, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void *)0);
    glEnableVertexAttribArray(0);

    glGenBuffers(1, &btn->VBO_UV);
    glBindBuffer(GL_ARRAY_BUFFER, btn->VBO_UV);
    glBufferData(GL_ARRAY_BUFFER, 12 * sizeof(GLfloat), btn->uv, GL_STATIC_DRAW);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, (void *)0);

    glEnableVertexAttribArray(1);
    
    return btn;
}

void DrawButton(Button* btn)
{
    glUseProgram(btn->program);
    glDisable(GL_DEPTH_TEST);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, btn->texture->textureID);
    glUniform1i(glGetUniformLocation(btn->program, "myTextureSampler"), 0);

    glBindVertexArray(btn->VAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);

    glEnable(GL_DEPTH_TEST);
}

void ButtonProcess(Button* btn, GLFWwindow* window3D, Vector2* mousePos)
{
    HandlePress(btn, window3D, mousePos);
    DrawButton(btn);
}

void HandlePress(Button* btn, GLFWwindow* window3D, Vector2* mousePos)
{
    if(glfwGetMouseButton(window3D, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
    {
        printf("MOUSEPOS: (%f, %f)   POS: (%f, %f), SIZE: (%f, %f)\n", mousePos->X, mousePos->Y, btn->position.X, btn->position.Y, btn->size.X, btn->size.Y);
        if(mousePos->X >= btn->position.X && mousePos->X <= btn->size.X 
            && mousePos->Y <= btn->position.Y && mousePos->Y >= btn->size.Y)
        {
            if(btn->onClick)
                btn->onClick();
        }
    }
}

void DestroyButton(Button** btn)
{
    free((*btn)->texture);
    free(*btn);
}


void Button1OnClick()
{
    printf("PRESS\n");
}