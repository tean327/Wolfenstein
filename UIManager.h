#ifndef UIMANAGER_H_
#define UIMANAGER_H_

#include"Button.h"

typedef struct 
{
    ButtonPtr_ListNode* btnHead;
    GLFWwindow* window;
    Vector2* mousePos;
} UIstate;

void RenderUI(UIstate* state);

#endif