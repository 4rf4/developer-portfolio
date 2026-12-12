
#include <stdio.h>
#include <math.h>

#define PARTICLES 3
#define STEPS 10000
#define DT 0.001

/* Normalized gravitational parameter: G * M = 1 */
#define MU 1.0

typedef struct {
    double x, y;
    double vx, vy;
} Particle;

void acceleration(Particle p, double *ax, double *ay)
{
    double r2 = p.x * p.x + p.y * p.y;
    double r = sqrt(r2);

    *ax = -MU * p.x / (r2 * r);
    *ay = -MU * p.y / (r2 * r);
}

int main(void)
{
    Particle p[PARTICLES];
    double radii[PARTICLES] = {2.0, 3.0, 4.0};
    double pi = acos(-1.0);
    int i, step;

    FILE *file = fopen("orbit.csv", "w");

    if (file == NULL) {
        printf("Could not create orbit.csv\n");
        return 1;
    }

    fprintf(file, "time,id,x,y\n");

    /* Initialize circular orbits */
    for (i = 0; i < PARTICLES; i++) {
        double angle = 2.0 * pi * i / PARTICLES;
        double r = radii[i];
        double speed = sqrt(MU / r);

        p[i].x = r * cos(angle);
        p[i].y = r * sin(angle);

        p[i].vx = -speed * sin(angle);
        p[i].vy =  speed * cos(angle);
    }

    /* Simulate motion */
    for (step = 0; step <= STEPS; step++) {
        double time = step * DT;

        for (i = 0; i < PARTICLES; i++) {
            fprintf(file, "%.6f,%d,%.9f,%.9f\n",
                    time, i, p[i].x, p[i].y);
        }

        if (step == STEPS)
            break;

        for (i = 0; i < PARTICLES; i++) {
            double ax, ay, new_ax, new_ay;
            double old_ax, old_ay;

            acceleration(p[i], &old_ax, &old_ay);

            /* Update position */
            p[i].x += p[i].vx * DT
                    + 0.5 * old_ax * DT * DT;

            p[i].y += p[i].vy * DT
                    + 0.5 * old_ay * DT * DT;

            /* Calculate acceleration at new position */
            acceleration(p[i], &new_ax, &new_ay);

            /* Update velocity */
            p[i].vx += 0.5 * (old_ax + new_ax) * DT;
            p[i].vy += 0.5 * (old_ay + new_ay) * DT;
        }
    }

    fclose(file);

    printf("Simulation complete!\n");
    printf("Particles simulated: %d\n", PARTICLES);
    printf("Time simulated: %.2f\n", STEPS * DT);
    printf("Results saved to orbit.csv\n");

    return 0;
}
