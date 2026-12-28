#include "allfunc.h"

SHHEAD* init_shelflist(void)
{
    SHHEAD *hp = (SHHEAD*)malloc(sizeof(SHHEAD));
    if (hp == NULL)
    {
        CloseSVGA();
        printf("Memory allocation failed for SHHEAD!\n");
        exit(1);
    }
    hp->head = NULL;
    hp->length = 3;
    return hp;
}

SHHEAD* create_shelflist(SHHEAD* hp, int *item)
{
    int i, r, c;
    SHNODE *p, *prev = NULL;
    (void)item;

    if (hp == NULL) return NULL;

    for (i = 0; i < hp->length; i++)
    {
        p = (SHNODE*)malloc(sizeof(SHNODE));
        if (p == NULL)
        {
            CloseSVGA();
            printf("Memory allocation failed for SHNODE!\n");
            exit(1);
        }

        p->shelf.type = i + 1;
        p->shelf.x = shelfpoint[i].x;
        p->shelf.y = shelfpoint[i].y;
        p->shelf.num = 0;
        for (r = 0; r < 2; r++)
            for (c = 0; c < 5; c++)
                p->shelf.item[r][c] = 0;
        p->next = NULL;

        if (i == 0)
            hp->head = p;
        else
            prev->next = p;
        prev = p;
    }
    return hp;
}

void reset_shelf(SHHEAD* hp, int *item)
{
    SHNODE *p;
    int r, c;
    (void)item;

    if (hp == NULL) return;
    p = hp->head;
    while (p != NULL)
    {
        p->shelf.num = 0;
        for (r = 0; r < 2; r++)
            for (c = 0; c < 5; c++)
                p->shelf.item[r][c] = 0;
        p = p->next;
    }
}

void free_shelf(SHHEAD *hp)
{
    SHNODE *p, *q;
    if (hp == NULL) return;
    p = hp->head;
    while (p != NULL)
    {
        q = p->next;
        free(p);
        p = q;
    }
    free(hp);
}
