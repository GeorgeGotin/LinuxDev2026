#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

int S = 6;
char wall = '#';
char room = '.';

char *
generate_maze()
{
    srand(time(NULL));
    char *maze = calloc((2 * S + 1) * (2 * S + 1), sizeof(char));
    if (!maze) {
        return NULL;
    }
    memset(maze, wall, (2 * S + 1) * (2 * S + 1));
    int (*stack)[2] = calloc(S * S, sizeof(int[2]));
    if (!stack) {
        free(maze);
        return NULL;
    }
    int top = 0, bottom = 0;
    stack[top][0] = 0;
    stack[top][1] = 0;
    maze[(2 * S + 1) + 1] = room;
    top += 1;
    while (top > bottom) {
        int x = -1, y = -1, idx = 0;
        while (x == -1 && y == -1) {
            idx = rand() % (top - bottom);
            x = stack[bottom + idx][0];
            y = stack[bottom + idx][1];
        }
        maze[(2 * x + 1) * (2 * S + 1) + (2 * y + 1)] = room;
        if ((x - 1) >= 0 && maze[(2 * x - 1) * (2 * S + 1) + (2 * y + 1)] != room) {
            maze[(2 * x) * (2 * S + 1) + (2 * y + 1)] = room;
            maze[(2 * x - 1) * (2 * S + 1) + (2 * y + 1)] = room;
            stack[top][0] = x - 1;
            stack[top][1] = y;
            top++;
        }
        if (x + 1 < S && maze[(2 * x + 3) * (2 * S + 1) + (2 * y + 1)] != room) {
            maze[(2 * x + 2) * (2 * S + 1) + (2 * y + 1)] = room;
            maze[(2 * x + 3) * (2 * S + 1) + (2 * y + 1)] = room;
            stack[top][0] = x + 1;
            stack[top][1] = y;
            top++;
        }
        if (y - 1 >= 0 && maze[(2 * x + 1) * (2 * S + 1) + (2 * y - 1)] != room) {
            maze[(2 * x + 1) * (2 * S + 1) + (2 * y)] = room;
            maze[(2 * x + 1) * (2 * S + 1) + (2 * y - 1)] = room;
            stack[top][0] = x;
            stack[top][1] = y - 1;
            top++;
        }
        if (y + 1 < S && maze[(2 * x + 1) * (2 * S + 1) + (2 * y + 3)] != room) {
            maze[(2 * x + 1) * (2 * S + 1) + (2 * y + 2)] = room;
            maze[(2 * x + 1) * (2 * S + 1) + (2 * y + 3)] = room;
            stack[top][0] = x;
            stack[top][1] = y + 1;
            top++;
        }
        stack[bottom + idx][0] = -1;
        stack[bottom + idx][1] = -1;
        while (bottom < top && stack[bottom][0] == -1 && stack[bottom][1] == -1) {
            bottom++;
        }
    }
    free(stack);
    return maze;
}

int
main()
{
    char *maze = generate_maze();
    if (!maze) {
        return 1;
    }
    for (int idx = 0; idx < 2 * S + 1; idx++) {
        printf("%.*s\n", 2 * S + 1, maze + idx * (2 * S + 1));
    }
    free(maze);
}