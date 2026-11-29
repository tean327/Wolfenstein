#include"UIManager.h"

void RenderUI(UIstate* state)
{
    glfwMakeContextCurrent(state->window);
    
    ButtonPtr_ListNode* btn = state->btnHead->next;
    while(btn)
    {
        if(btn->VALUE)
            ButtonProcess(btn->VALUE, state->window, state->mousePos);
        btn = btn->next;
    }
}