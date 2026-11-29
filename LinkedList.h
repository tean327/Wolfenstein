#ifndef DATASTRUCTURES_H_
#define DATASTRUCTURES_H_
#include"Ennemy.h"
#include <stdlib.h>


#define DEFINE_LIST(type)                                                                                                                                            \
    typedef struct type##_list_node                                                                                                                                  \
    {                                                                                                                                                                \
        type VALUE;                                                                                                                                                  \
        /*destroy sert a pointer vers une fonction pour détruire les valeurs de la liste (free notamment)mais par exemple                                           \
         pour une list de int il ne faut surtout pas les free donc dans ce cas la ou envoie un pointeur NULL dans createlist*/                                       \
        void (*destroy)(type *);                                                                                                                                     \
        /* besoin de passer par une fonction auxiliaire pour strcmp car elle prend des paramètres de types cont char* et nn char*                                   \
        et sinonca compile pas                                                                                                                                       \
        de cette manière on peut garder la mutabilité des char* avec la comparaison*/                                                                                \
        int (*compare)(type, type);                                                                                                                                  \
        type (*copy)(type);                                                                                                                                          \
        struct type##_list_node *next;                                                                                                                               \
        struct type##_list_node *tail;                                                                                                                                                             \
    } type##_ListNode;                                                                                                                                               \
                                                                                                                                                                     \
    static type##_ListNode *type##CreateList(void (*destroyFunc)(type *), int (*compareFunc)(type, type), type (*copy)(type)) \
    {                                                                                                                                                                \
        type##_ListNode *head = (type##_ListNode *)malloc(sizeof(type##_ListNode));                                                                                  \
        if (!head)                                                                                                                                                   \
        {                                                                                                                                                            \
            printf("Unabled to allocated memory for -list\n");                                                                                                       \
            return NULL;                                                                                                                                             \
        }                                                                                                                                                            \
        head->next = NULL;                                                                                                                                           \
        head->destroy = destroyFunc;                                                                                                                                 \
        head->compare = compareFunc;                                                                                                                                 \
        head->copy = copy;                                                                                                                                           \
        head->tail = NULL;                                                                                                                                                             \
        return head;                                                                                                                                                 \
    }                                                                                                                                                                \
                                                                                                                                                                     \
    /*If type is a string you need to pass strdup(value) as parameter*/                                                                                              \
    static void type##AddAtEndOfList(type##_ListNode *head, type value)                                                                                                     \
    {                                                                                                                                                                \
        type##_ListNode *newNode = (type##_ListNode *)malloc(sizeof(type##_ListNode));                                                                               \
        if (newNode == NULL)                                                                                                                                         \
        {                                                                                                                                                            \
            printf("Unable to allocate memory for new node\n");                                                                                                      \
            exit(1);                                                                                                                                                 \
        }                                                                                                                                                            \
        newNode->compare = head->compare;                                                                                                                            \
        newNode->destroy = head->destroy;                                                                                                                            \
        newNode->copy = head->copy;                                                                                                                                  \
        if (newNode->copy)                                                                                                                                           \
            newNode->VALUE = newNode->copy(value);                                                                                                                   \
        else                                                                                                                                                         \
            newNode->VALUE = value;                                                                                                                                  \
        newNode->next = NULL;                                                                                                                                        \
        if (head->next == NULL)                                                                                                                                      \
        {                                                                                                                                                            \
            head->next = newNode;                                                                                                                                    \
            head->tail = newNode;                                                                                                                                    \
        }                                                                                                                                                            \
        else                                                                                                                                                         \
        {                                                                                                                                                            \
            head->tail->next = newNode;                                                                                                                              \
            head->tail = newNode;                                                                                                                                 \
        }                                                                                                                                                            \
    }                                                                                                                                                                \
    static type##_ListNode *type##GetListNodeFromValue(type##_ListNode *head, type value)                                                                                   \
    {                                                                                                                                                                \
        type##_ListNode *searchNode = head->next;                                                                                                                    \
        while (searchNode != NULL)                                                                                                                                   \
        {                                                                                                                                                            \
            if (searchNode->compare)                                                                                                                                 \
            {                                                                                                                                                        \
                if (searchNode->compare(searchNode->VALUE, value) == 0)                                                                                              \
                {                                                                                                                                                    \
                    return searchNode;                                                                                                                               \
                }                                                                                                                                                    \
            }                                                                                                                                                        \
            else                                                                                                                                                     \
            {                                                                                                                                                        \
                if (searchNode->VALUE == value)                                                                                                                      \
                {                                                                                                                                                    \
                    return searchNode;                                                                                                                               \
                }                                                                                                                                                    \
            }                                                                                                                                                        \
            searchNode = searchNode->next;                                                                                                                           \
        }                                                                                                                                                            \
        return NULL;                                                                                                                                                 \
    }                                                                                                                                                                \
    static void type##FreeListMemory(type##_ListNode **head)                                                                                                                 \
    {                                                                                                                                                  \
        type##_ListNode *tmp;                                                                                                                                        \
        while (*head)                                                                                                                                         \
        {                                                                                                                                                            \
            tmp = (*head);                                                                                                                                              \
            (*head) = (*head)->next;                                                                                                                                       \
            /*ici test de "l'existence" de la fonction destroy si elle est pas null                                                                                  \
             cela veut dire que  et VALUE doit etre free et donc on doit appelé destroy*/                                                                            \
            if (tmp->destroy && tmp->VALUE)                                                                                                                                        \
            {                                                                                                                                                        \
                tmp->destroy((void *)&tmp->VALUE);                                                                                                                           \
            }                                                                                                                                                        \
            free(tmp);                                                                                                                                               \
        }                                                                                                                                                          \
    }


#pragma region List

typedef struct nodeWall
{
    Vector2 *position;
    Vector2 *size;
} Wall;

typedef struct ListWallNode
{
    Wall *VALUE;
    struct ListWallNode *next;
} ListWall;

typedef struct ListEnnemyNode
{
    Ennemy* VALUE;
    struct ListEnnemyNode* previous;
    struct ListEnnemyNode* next;
} ListEnnemy;

#pragma endregion

ListWall* CreateListWall();
void AddAtEndOfListWall(Wall *value, ListWall *head);
int IsInsideListWall(ListWall *head, Wall *value);
void FreeListWallMemory(ListWall *head);

ListEnnemy* CreateListEnnemy();
void AddAtEndOfListEnnemy(Ennemy *value, ListEnnemy *head);
int IsInsideListEnnemy(ListEnnemy *head, Ennemy *value);
void FreeListEnnemyMemory(ListEnnemy *head, GLFWwindow *window2D, GLFWwindow *window3D);
#endif