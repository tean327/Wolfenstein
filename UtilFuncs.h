#ifndef UTIL_FUNCS_H_
#define UTIL_FUNCS_H_

#include"Librairies/include/glad/glad.h"
#include"Librairies/include/GLFW/glfw3.h"
#include"mathFuncs.h"

int KeyPressed(int key, GLFWwindow* window, GLFWwindow* window3D);
int IsMouseMoving(Vector2 lastMousePos, Vector2 mousePos);

#endif