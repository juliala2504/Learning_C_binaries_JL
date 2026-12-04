//I'm putting conversion functions in here, the mass to L stuff


#include "functions.h"


double MtoL(double simMass, Relation *rel, int entries)
{
    // Check that the input mass is within the range of the relation. If outside the range, warn the user, but power through, and then the user can mess with their tables if they really want. Or we just accept it will be a lil funky at the edges.

    double mass_lo = rel->mass[0];
    double mass_hi = rel->mass[entries-1];



    if(simMass < mass_lo || simMass > mass_hi)
    {
        //printf("this mass is outside the range, so we will set it to the limit, but really you should change it, friend. \n");

        if(simMass < mass_lo)
        {
           // printf("Setting to minimum possible value.\n");
            simMass = mass_lo;
        }

        if(simMass > mass_hi)
        {
            // printf("Setting to maximum possible value.\n");
            simMass = mass_hi;
        }

    }


    // printf("The input mass is = %f M\u2299.\n", simMass);


    //if yes (and it should be by now anyway), get the value one up, and one down, and get the midpoint

    // go through the reference relation table, and read the value and the value of the next mass. This only works because the relation is already sorted
    double mBol;

    for( int i=0 ; i<entries-1 ; ++i )
    {
        double thisMass = rel->mass[i];
        double nextMass = rel->mass[i+1];


        if(simMass >= thisMass && simMass <=nextMass)
        {
            //then we will take the midpoint of these masses and use it to do Maths.

            double thismBol = rel->mbol[i];
            double nextmBol = rel->mbol[i+1];

            mBol = ((simMass-thisMass)*(nextmBol-thismBol))/(nextMass-thisMass) + thismBol;
        }
    }

    // printf("We will use a mbol of %f.\n", mBol);

    // convert magnitude to luminosity
    double lumsol = pow(10.0, 0.4*(mBol_sol - mBol)); //luminosity in solar units

    // printf("The luminosity is %f L\u2299.\n", lumsol);

    return lumsol;

}



double LtoM(double thisLum, Relation *rel, int entries)
{

    double input_mBol = mBol_sol - 2.5*log10f(thisLum);


    // next, check if the mBol is in the correct range in the table.

    double mbol_lo = rel->mbol[entries -1]; //mbol_lo is the least positive mbol i.e. weirdly, the brightest
    double mbol_hi = rel->mbol[0];

    // if outside the range, warn the user, but power on as much as possible
    if(input_mBol < mbol_lo || input_mBol > mbol_hi)
    {
        //printf("this mass is outside the range, so we will set it to the limit, but really you should change it, friend. \n");

        if(input_mBol < mbol_lo)
        {
            // printf("Setting to minimum possible value.\n");
            input_mBol = mbol_lo;
        }

        if(input_mBol > mbol_hi)
        {
            // printf("Setting to maximum possible value.\n");
            input_mBol = mbol_hi;
        }

    }

    //now we have the actual mbol we are using, find the right mass interval, and do the linear interpolation

    double myMass;

    for( int i=0 ; i<entries-1 ; ++i )
    {
        double thismBol = rel->mbol[i];
        double nextmBol = rel->mbol[i+1];

        if(input_mBol <= thismBol && input_mBol >=nextmBol)
        {
            //then we will take the midpoint of these masses and use it to do Maths.

            double thisMass = rel->mass[i];
            double nextMass = rel->mass[i+1];

            myMass = ((input_mBol-thismBol)*(nextMass-thisMass))/(nextmBol-thismBol) + thisMass;

            //printf("The mass is %f M\u2299.\n", myMass);
        }
    }

    return myMass;

}
