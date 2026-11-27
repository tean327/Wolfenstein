#include "UtilFuncs.h"


int KeyPressed(int key, GLFWwindow* window, GLFWwindow* window3D)
{
    return glfwGetKey(window, key) || glfwGetKey(window3D, key);
}

int IsMouseMoving(Vector2 lastMousePos, Vector2 mousePos)
{
    if (lastMousePos.X != mousePos.X)
        return 0;
    return 1;
}