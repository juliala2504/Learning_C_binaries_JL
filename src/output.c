// this file writes the apparent and true masses in a textfile, so that they can be plotted

#include "output.h"
#include <stdio.h>

int write_comparison(const char *path, const Cluster *cluster)
{
    FILE *file = fopen(path, "w");
    // Write header
    fprintf(file, "# m1 m2 m_total m_obs diff\n");

    for (int i = 0; i < cluster->count; i++) {
        const Star *s = &cluster->stars[i];
        double m_total = s->m1 + s->m2;   /* m2 ist 0.0 for single stars */
        double diff = m_total - s->mObs;

        fprintf(file, "%.6f %.6f %.6f %.6f %.6f\n",
                s->m1, s->m2, m_total, s->mObs, diff);
    }

    fclose(file);
    return 0;
}