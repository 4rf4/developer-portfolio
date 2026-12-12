
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main(void)
{
    char map[SIZE][SIZE + 1] = {
        "##########",
        "#...*....#",
        "#.##.##..#",
        "#....#...#",
        "##.#...#.#",
        "#..*.....#",
        "#.###.##.#",
        "#....#...#",
        "#..#...E.#",
        "##########"
    };

    int px = 1, py = 1;
    int dx = 8, dy = 1;
    int energy = 0;
    int moves = 0;
    char input;
    int running = 1;

    srand((unsigned)time(NULL));

    printf("=== NEON // BREACH ===\n");
    printf("Collect 2 energy cores (*) and reach E.\n");
    printf("Avoid the security drone D!\n");

    while (running)
    {
        int x, y;

        printf("\nEnergy: %d/2 | Moves: %d\n",
               energy, moves);

        for (y = 0; y < SIZE; y++)
        {
            for (x = 0; x < SIZE; x++)
            {
                if (x == px && y == py)
                    printf("P ");
                else if (x == dx && y == dy)
                    printf("D ");
                else
                    printf("%c ", map[y][x]);
            }
            printf("\n");
        }

        printf("\nMove (W/A/S/D), Q to quit: ");

        if (scanf(" %c", &input) != 1)
            break;

        if (input == 'q' || input == 'Q')
            break;

        int nx = px;
        int ny = py;

        if (input == 'w' || input == 'W')
            ny--;
        else if (input == 's' || input == 'S')
            ny++;
        else if (input == 'a' || input == 'A')
            nx--;
        else if (input == 'd' || input == 'D')
            nx++;
        else
        {
            printf("Unknown command!\n");
            continue;
        }

        if (map[ny][nx] != '#')
        {
            px = nx;
            py = ny;
            moves++;
        }
        else
        {
            printf("Blocked by a wall!\n");
        }

        if (px == dx && py == dy)
        {
            printf("SYSTEM FAILURE: The drone caught you!\n");
            running = 0;
            continue;
        }

        if (map[py][px] == '*')
        {
            energy++;
            map[py][px] = '.';
            printf("Energy core acquired!\n");
        }

        if (map[py][px] == 'E')
        {
            if (energy == 2)
            {
                printf("ACCESS GRANTED! YOU ESCAPED!\n");
                printf("Final moves: %d\n", moves);
                running = 0;
                continue;
            }
            else
            {
                printf("EXIT LOCKED! Find both energy cores.\n");
            }
        }

        /* Drone moves randomly by one cell. */
        {
            int direction = rand() % 4;
            int ex = dx;
            int ey = dy;

            if (direction == 0)
                ey--;
            else if (direction == 1)
                ey++;
            else if (direction == 2)
                ex--;
            else
                ex++;

            if (map[ey][ex] != '#')
            {
                dx = ex;
                dy = ey;
            }
        }

        if (px == dx && py == dy)
        {
            printf("SYSTEM FAILURE: The drone caught you!\n");
            running = 0;
        }
    }

    printf("\nNEON // BREACH terminated.\n");

    return 0;
}
