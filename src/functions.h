#ifndef _FUNCTIONS_H_INCLUDED_
#define _FUNCTIONS_H_INCLUDED_

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "reader.h"


#define mBol_sol 4.74

/*
 * takes a mass and converts it to a luminosity, based on the relationship in rel
 * mass: the mass of a given star [solar units]
 * rel: the structure containing the relationship between mass, mass [solar units], and absolute bolometric magnitude, mbol [no units]
 * entries: the number of rows in the structure containing the relation [no units]
 * returns the luminosity of an object with that mass [solar units].
 */
double MtoL(double mass, Relation *rel, int entries);


/*
 * takes a luminosity and converts it to a mass, based on the relationship in rel
 * thisLum: the luminosity of a given star [solar units]
 * rel: the structure containing the relationship between mass, mass [solar units], and absolute bolometric magnitude, mbol [no units]
 * entries: the number of rows in the structure containing the relation [no units]
 * returns the mass of an object with that luminosity [solar units].
 */
double LtoM(double thisLum, Relation *rel, int entries);


#endif //_FUNCTIONS_H_INCLUDED
