#include"GameManager.h"

static float mat1[16] = {1, 0, 0, 0,
                  0, 1, 0, 0,
                  0, 0, 1, 0,
                  0, 0, 0, 1};

void UpdateScene(GameState *state, GameContext *context, MouseState *mouse, float dTime)
{
    glfwMakeContextCurrent(context->window2D);
    glUseProgram(context->Program);

    for (int i = 0; i < 16; i++)
        state->modelMat[i] = mat1[i];
    glUniformMatrix4fv(state->mvpLocation, 1, GL_FALSE, state->modelMat);

    

    glClearColor(0.7f, 0.5f, 0.7f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glUseProgram(context->Program);

    glBindVertexArray(state->VAO_Grid);
    glDrawArrays(GL_TRIANGLES, 0, state->gridVertCount);

    DrawRays(state->player, state->headWall, state->rays, state->RayVertices, &state->VAO_Rays, &state->VBO_RayVertices, &state->VBO_RayColor);

    glBindVertexArray(state->VAO_Rays);
    glDrawArrays(GL_LINES, 0, NUMBER_OF_RAYS * 2);
    glBindVertexArray(0);

    if (state->ennemyHead)
        Draw2DEnnemies(state->ennemyHead);

    PlayerProcess(state->player, context->window2D, context->window3D, dTime, state->headWall, state->origin, mouse->lastMousePos, mouse->mousePos, mouse->mouseSpeed, state->modelMat, state->mvpLocation);

    glfwSwapBuffers(context->window2D);

    glfwMakeContextCurrent(context->window3D);
    glClearColor(0.7f, 0.5f, 0.7f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glUseProgram(context->Program);
    glUniformMatrix4fv(state->mvpLocation, 1, GL_FALSE, mat1);

    // Separe la fenetre en deux rectangle de couleur différente, pour toit et sol
    glEnable(GL_SCISSOR_TEST);

    glScissor(0, HEIGHT / 2, WIDTH, HEIGHT / 2);
    glClearColor(0.7f, 0.5f, 0.7f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glScissor(0, 0, WIDTH, HEIGHT / 2);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glDisable(GL_SCISSOR_TEST);
    //=================================================================================

    if (state->ennemyHead)
    {
        ListEnnemy *crrnt = state->ennemyHead->next;
        int currentSpaceState = KeyPressed(GLFW_KEY_SPACE, context->window2D, context->window3D);
        int i = 0;
        while (crrnt)
        {
            
            int vertCount = CreateEnnemy3DVertices(crrnt->VALUE, state->rays, state->player->position.X, state->player->position.Y, state->player->angle);
            if (vertCount > 0)
            {
                glBindVertexArray(crrnt->VALUE->VAO3D);
                glDrawArrays(GL_TRIANGLES, 0, vertCount);
                glBindVertexArray(0);

                crrnt->VALUE->timeSinceLastShoot += dTime;
                ShootPlayer(state->player, crrnt->VALUE);
            }

            if (currentSpaceState == 0 && currentSpaceState != state->keySpacePreviousState)
            {
                ListEnnemy *next = crrnt->next;
                if (Shoot(state->player, &crrnt, context->window2D, context->window3D))
                {
                    crrnt = next;
                    continue;
                }
            }
            crrnt = crrnt->next;
            i++;
        }
        state->keySpacePreviousState = currentSpaceState;
    }

    Create3DWalls(state->rays, &state->VAO_Walls, &state->VBO_3D_Vert, &state->VBO_3D_Color, state->Wall3DVert, state->Wall3DColor, 18 * NUMBER_OF_RAYS * (int)sizeof(GLfloat), 18 * NUMBER_OF_RAYS * (int)sizeof(GLfloat));
    
    printf("=============================================\n");
    for(int i = 0; i < 18 * NUMBER_OF_RAYS; i += 3)
    {
        printf("X: %f, Y: %f, Z: %f\n", state->Wall3DVert[i], state->Wall3DVert[i+1], state->Wall3DVert[i+2]);
    }
    printf("=============================================\n");

    glBindVertexArray(state->VAO_Walls);
    glDrawArrays(GL_TRIANGLES, 0, NUMBER_OF_RAYS * 6);
    glBindVertexArray(0);

    if (state->playerCrosshair)
    {
        glUseProgram(context->textureProgram);
        glDisable(GL_DEPTH_TEST);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, state->playerCrosshair->textureID);
        glUniform1i(glGetUniformLocation(context->textureProgram, "myTextureSampler"), 0);

        glBindVertexArray(state->VAO_UI);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);

        glEnable(GL_DEPTH_TEST);
    }

    glfwSwapBuffers(context->window3D);
}

void RenderScene()
{
}