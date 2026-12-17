/*
 * ============================================================
 * main.c — Main program
 * ============================================================
 *
 * WHAT DOES THIS PROGRAM?
 * It is the entry point: the operating system starts the program
 * at main(). Here we:
 *   1. read the relation file (mass vs. magnitude),
 *   2. read star cluster files,
 *   3. print some information to check that the reading works,
 *   4. free all the memory we reserved.
 *
 */



#include <stdio.h>
#include <stddef.h>
#include <math.h>
#include "reader.h"
#include "functions.h"
#include "output.h"

//0 = success, anything else = error.
// "void" means it takes no command line arguments.

int main (void)
{
        // Create a Relation variable on the stack. This is not the data itself, only the container: two pointers (mbol, mass) and a count. The actual arrays are reserved later by read_relation() which returns 0 on success and -1 on error

        Relation rel;

        // The "&rel" gives the function the ADDRESS of the variable, so it can fill in the pointers and the count. The & symbol always defines the address for a pointer
        // If 'double' is the variable, then 'double*' is its pointer, *pointer' is then the variable where '&var' is the pointer.

        if (read_relation("files/The_mass_Mv_data_in_AppA_KTG93.dat", &rel) != 0) {
            /* Something went wrong: stop the program and report an error. */
            return 1;   /* 1 = program ended with an error */
        }

        /* rel.count was set by read_relation(), so we can print it. */
        printf("Relation: %d rows read.\n", rel.count);

        /* Only look at rel.mbol[0] and rel.mass[0] if there is at least
         *      one row. Otherwise we would read memory that does not exist. */
        if (rel.count > 0) {
            /* rel.mbol is a pointer to an array. The [0] takes the first
             *          element, just like with any normal array. */
            printf("First row: Mbol = %f, mass = %f\n",
                   rel.mbol[0], rel.mass[0]);
        }


        /* ============================================================
         * PART 2: read star cluster files
         * ============================================================ */


        const char *files[] = {
            "files/SC100Myr.dat",
            "files/SC200Myr.dat",
            "files/SC300Myr.dat"
        };

        /* Go through the three files one by one */

        for (int f = 0; f < 3; f++) {

        /* Cluster variable is only the container. The array of stars is reserved inside read_cluster(). */
            Cluster c;



        if (read_cluster(files[f], &c) != 0) {
            return 1;   /* error: stop the program */
        }

        /* Print how many stars the file contains*/

        printf("%s: %d entries\n", files[f], c.count);


        /* Count how many binaries
         * We go through all stars one by one and look at the is_binary
         * flag: 1 = binary, 0 = single star */

        int binaries = 0;

        /* A for loop: i starts at 0, runs while i is smaller than the
         *      number of stars, and increases by 1 each time. */
        for (int i = 0; i < c.count; i++) {
            /* c.stars[i] is the i-th Star. The dot (.) reads a field
             *          of that Star, here is_binary. */
            if (c.stars[i].is_binary == 1) {
                binaries++;   /* same as: binaries = binaries + 1 */
            }
        }

        printf("Cluster: %d entries, of which %d binary systems.\n",
               c.count, binaries);


        // ILG: adding the luminosity loop through all the stars here. Have to split them into binaries and singles because otherwise we end up with a small additional luminosity in the single stars

        for ( int i=0; i<c.count; i++)
        {
            if (c.stars[i].is_binary)
            {
                //calculate l1 and l2;
                //printf("CURRENT input mass is %f.\n", c.stars[i].m1);

                double l1 = MtoL(c.stars[i].m1, &rel, rel.count);
                double l2 = MtoL(c.stars[i].m2, &rel, rel.count);

                c.stars[i].ltot = l1+l2;
                c.stars[i].mObs = LtoM(c.stars[i].ltot, &rel, rel.count);

                //printf("this star's luminosity is %f L\u2299.\n", c.stars[i].ltot);
                //printf("this binary star's observed mass is %f M\u2299.\n", c.stars[i].mObs);
            }

            else
            {
                // calculate l1, assign l2 as 0. This is overcomplicated for sure, given I don't even need to convert the mass, but it keeps everything looking similar. If doing HPC, then comment this bit out I guess, and just make m_obs = m1.

                double l1 = MtoL(c.stars[i].m1, &rel, rel.count);

                c.stars[i].ltot = l1;
                c.stars[i].mObs = LtoM(c.stars[i].ltot, &rel, rel.count);

                // printf("this star's observed mass is %f M\u2299.\n", c.stars[i].mObs);
                // printf("this star's luminosity is %f L\u2299.\n", c.stars[i].ltot);
            }
        }


        /* Print the first five entries as a check that the data was read correctly. ILG editing to also print the observed mass if it were a single system*/

        int n = 15;


        printf("\nFirst %d entries:\n", n);

        /* The condition "i < 5 && i < c.count" stops at 5 entries,
         *      or earlier if the cluster has fewer than 5 entries. */
        for (int i = 0; i < n && i < c.count; i++) {
            if (c.stars[i].is_binary) {
                /* Binary: print both masses. */
                printf("  Binary system: %f + %f. Observed mass: %f\n",
                       c.stars[i].m1, c.stars[i].m2, c.stars[i].mObs);
            } else {
                /* Single star: only m1 is meaningful. */
                printf("  Single star:   %f.            Observed mass: %f\n", c.stars[i].m1, c.stars[i].mObs);
            }
        }


        // part 3: apparent and true masses for plot
        const char *outs[] = {
            "output/SC100Myr_out.dat",
            "output/SC200Myr_out.dat",
            "output/SC300Myr_out.dat"
        };
        
        if (write_comparison(outs[f], &c) != 0) {
            return 1;
        }



        /* Free the memory before the next file */

        free_cluster(&c);
        }




        /* We are done with the relation data, so free its memory now.
         *      "&rel" passes the address again, so free_relation() can set the
         *      pointers to NULL afterwards. */

        free_relation(&rel);



        return 0;
}
