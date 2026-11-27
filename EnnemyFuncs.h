#ifndef ENNEMY_FUNCS_H_
#define ENNEMY_FUNCS_H_

#include"Ennemy.h"
#include"Player.h"
#include"Ray.h"

void KillEnnemy(ListEnnemy** node, GLFWwindow *window2D, GLFWwindow *window3D);
void Draw2DEnnemies(ListEnnemy *ennemyHead);
int CreateEnnemy3DVertices(Ennemy *Ennemy, Ray **rays, int playerPosX, int playerPosY, float playerAngle);
void ShootPlayer(Player* p, Ennemy* e);

#endif
