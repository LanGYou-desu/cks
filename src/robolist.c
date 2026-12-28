#include "allfunc.h"

ROHEAD* init_robolist(int robonum)
{
    ROHEAD *hp = (ROHEAD*)malloc(sizeof(ROHEAD));
    if (hp == NULL)
    {
        CloseSVGA();
        printf("Memory allocation failed for ROHEAD!\n");
        exit(1);
    }
    hp->head = NULL;
    hp->length = robonum;
    return hp;
}

ROHEAD* create_robolist(ROHEAD* hp)
{
    int i;
    RONODE *p, *prev = NULL;

    if (hp == NULL) return NULL;

    for (i = 0; i < hp->length; i++)
    {
        p = (RONODE*)malloc(sizeof(RONODE));
        if (p == NULL)
        {
            CloseSVGA();
            printf("Memory allocation failed for RONODE!\n");
            exit(1);
        }

        p->robot.id = i + 1;
        p->robot.x = 576 - 64 * i;
        p->robot.y = 710;
        p->robot.flag = 0;
        p->robot.energy = 100.0f;
        p->next = NULL;

        if (i == 0)
            hp->head = p;
        else
            prev->next = p;
        prev = p;
    }
    return hp;
}

void traversal_robolist(ROHEAD* hp)
{
    RONODE *p;
    if (hp == NULL) return;
    p = hp->head;
    while (p != NULL)
    {
        p = p->next;
    }
}

void free_robolist(ROHEAD *hp)
{
    RONODE *p, *q;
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

void turn_list(ROHEAD *hp, Robot *robot)
{
    int i;
    RONODE *p1;
    Robot *p2 = robot;
    char fname[32];
    char removefile[3][30] = {
        "path\\robot1.log",
        "path\\robot2.log",
        "path\\robot3.log"
    };

    if (hp == NULL || robot == NULL) return;

    for (i = 0; i < 3; i++)
    {
        remove(removefile[i]);
    }

    p1 = hp->head;
    while (p1 != NULL && p2 != NULL)
    {
        p2->id = p1->robot.id;
        p2->x = p1->robot.x;
        p2->y = p1->robot.y;
        p2->prev_x = p1->robot.x;
        p2->prev_y = p1->robot.y;
        p2->tx = p1->robot.x;
        p2->ty = p1->robot.y;
        p2->orig_tx = p1->robot.x;
        p2->orig_ty = p1->robot.y;
        p2->battery = p1->robot.energy;
        p2->cargo_type = 0;
        p2->reached = 0;
        p2->state = 0;

        sprintf(fname, "path\\robot%d.log", p2->id);
        p2->logfile = fopen(fname, "w");
        if (p2->logfile != NULL)
        {
            setvbuf(p2->logfile, NULL, _IOFBF, 1024);
        }

        p1 = p1->next;
        p2 = p2->next;
    }
}

void turn_list_back(ROHEAD *hp, Robot *robot)
{
    RONODE *p1;
    Robot *p2 = robot;

    if (hp == NULL || robot == NULL) return;
    p1 = hp->head;
    while (p1 != NULL && p2 != NULL)
    {
        p1->robot.energy = p2->battery;
        p1 = p1->next;
        p2 = p2->next;
    }
}

Robot* createRoboList(ROHEAD *hp)
{
    int i, k;
    Robot *p = NULL;
    Robot *head = NULL;

    if (hp == NULL || hp->length <= 0) return NULL;

    for (i = 0; i < hp->length; i++)
    {
        Robot *node = (Robot*)malloc(sizeof(Robot));
        if (node == NULL)
        {
            freeRoboList(head);
            return NULL;
        }
        node->id = i + 1;
        node->x = 0;
        node->y = 0;
        node->tx = 0;
        node->ty = 0;
        node->orig_tx = 0;
        node->orig_ty = 0;
        node->prev_x = 0;
        node->prev_y = 0;
        for (k = 0; k < 5; k++)
        {
            node->hist_dx[k] = 0;
            node->hist_dy[k] = 0;
        }
        node->hist_index = 0;
        node->escape_count = 0;
        node->same_pos_count = 0;
        node->battery = 100.0f;
        node->cargo_type = 0;
        node->reached = 0;
        node->state = 0;
        node->logfile = NULL;
        node->next = NULL;

        if (head == NULL)
            head = node;
        else
            p->next = node;
        p = node;
    }
    return head;
}

void setTarget(Robot *p, int tx, int ty)
{
    if (p == NULL) return;
    p->tx = tx;
    p->ty = ty;
    p->orig_tx = tx;
    p->orig_ty = ty;
    p->state = 0;
    p->reached = 0;
    p->same_pos_count = 0;
    p->escape_count = 0;
}

Robot* findRobot(Robot *head, int id)
{
    Robot *p = head;
    while (p != NULL)
    {
        if (p->id == id) return p;
        p = p->next;
    }
    return NULL;
}

void freeRoboList(Robot *head)
{
    Robot *p = head, *q;
    while (p != NULL)
    {
        q = p->next;
        if (p->logfile != NULL)
        {
            fclose(p->logfile);
            p->logfile = NULL;
        }
        free(p);
        p = q;
    }
}
