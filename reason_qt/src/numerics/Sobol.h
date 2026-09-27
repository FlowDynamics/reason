// Distribution.C                                                                                      0100644 0000765 0000144 00000001403 07313667145 012717  0                                                                                                    ustar   peter                           users                                                                                                                                                                                                                  // (C) Peter Schmitteckert
// Published under the Gnu Public License (GPL)
//

/*

#include <iostream>
#include <stdlib.h>
#include "Sobol.h"

void Rand_Sobol( double& x, double& y)
{
  static sobol_state_t SobolState(2);

  double v[2];
  sobol_get(&SobolState, 2, v);
  x = v[0];
  y = v[1];
}


void Rand_1( double& x, double& y)
{
	x = double(rand()) / RAND_MAX;
	y = double(rand()) / RAND_MAX;
}

void Rand_2( double& x, double& y)
{
	x = drand48();
	y = drand48();
}

int main(int argc, char* argv[])
{
	int N = 25;
 	int nHit = 0;
	double x , y, r;

	if( argc >1 )
		N = atoi( argv[1] );

	cout.precision(12);
    for( int i = 0; i < N; ++i)
	{
		//Bestimmung der Zufallszahl
		Rand_1( x, y );

		cout << i << " " << x << '\t' << y << '\t' << endl;
	}

    return 0;
}                                                                                                                                                                                                                                                             FlächeExakt.txt                                                                                     0100644 0000765 0000144 00000000161 07313402753 013247  0                                                                                                    ustar   peter                           users                                                                                                                                                                                                                  # 2.5583668440554294676e+00

*/

/*

output_precision = 12
phi = 2 * acos(0.815)
S = 0.5 * ( phi -sin(phi) )
A = pi - 4*S
                                                                                                                                                                                                                                                                                                                                                                                                               Makefile                                                                                            0100644 0000765 0000144 00000001013 07313420221 011547  0                                                                                                    ustar   peter                           users                                                                                                                                                                                                                  CFLAGS="-O3"

all: Sobol.o MonteCarlo MonteSobol Distribution

Sobol.o:	Sobol.h Sobol.C
	g++ -c $(CFLAGS) Sobol.C

MonteSobol:	Sobol.h Sobol.o MonteSobol.C
	g++ -c $(CFLAGS) MonteSobol.C
	g++ $(CFLAGS) MonteSobol.o  Sobol.o -o MonteSobol

MonteCarlo:	MonteCarlo.C
	g++ -c $(CFLAGS) MonteCarlo.C
	g++ $(CFLAGS) MonteCarlo.o  -o MonteCarlo

Distribution:	Sobol.h Sobol.o Distribution.C
	g++ -c $(CFLAGS) Distribution.C
	g++ $(CFLAGS)   Distribution.o Sobol.o -o Distribution

clean:
	rm *.o MonteSobol MonteCarlo Distribution                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                     MonteCarlo.C                                                                                        0100644 0000765 0000144 00000001553 07313667132 012305  0                                                                                                    ustar   peter                           users
*/


// Published under the Gnu Public License (GPL)
//

/*

#include <iostream>
#include <stdlib.h>

void Rand_1( double& x, double& y)
{
	x = double(rand()) / RAND_MAX;
	y = double(rand()) / RAND_MAX;
}

void Rand_2( double& x, double& y)
{
	x = drand48();
	y = drand48();
}

int main(int argc, char* argv[])
{
	int N = 25;
 	int nHit = 0;
	double x , y, r;

	if( argc >1 )
		N = atoi( argv[1] );

	for( int i = 0; i < N; ++i)
	{
		//Bestimmung der Zufallszahl
		Rand_1( x, y );

		// Einpassen ins umschließende Rechteck
		x = 2.0*x - 1.0;
		y = 2.0*y - 1.0;

		// Hit Test
		r = x*x + y*y;
		if( (r <= 1) ) //&& ( fabs(x) <= 0.815 ) && ( fabs(y) <= 0.815 ) )
			++nHit;

		// Ausgabe
		//cout << i << " " << x << '\t' << y << '\t'
		//	<< 4.0 * nHit / double(i+1) << endl;
	}

	cout.precision(12);
	cout << N << '\t' << 4.0 * nHit / double(N) << endl;
}



// MonteSobol.C                                                                                        0100644 0000765 0000144 00000002003 07313667327 012320  0                                                                                                    ustar   peter                           users                                                                                                                                                                                                                  // (C) Peter Schmitteckert
// Published under the Gnu Public License (GPL)
//

#include <iostream>
#include <stdlib.h>
#include "Sobol.h"

void Rand_Sobol( double& x, double& y)
{
	x = double(rand()) / RAND_MAX;
	y = double(rand()) / RAND_MAX;
}


*/

/*
int main(int argc, char* argv[])
{
	int N = 25;
 	int nHit = 0;
	double x , y, r;
	double v[2];

	sobol_state_t SobolState;

	if( argc >1 )
		N = atoi( argv[1] );

	if( sobol_init( &SobolState, 2) != 0)
		return -1;

	for( int i = 0; i < N; ++i)
	{
		//Bestimmung der Zufallszahl
		if( sobol_get(&SobolState, 2, v))
		return -1;

		// Einpassen ins umschließende Rechteck
		x = 2.0*v[0] - 1.0;
		y = 2.0*v[1] - 1.0;

		// Hit Test
		r = x*x + y*y;
		if( (r <= 1) && ( fabs(x) <= 0.815 ) && ( fabs(y) <= 0.815 ) )
			++nHit;

		// Ausgabe
		// cout << i << " " << x << '\t' << y << '\t'
		// << 4.0 * nHit / double(i+1) << '\t' << 4.0 * nHit / double(i+1) - 2.5583668440554294676 << endl;
	}

	cout.precision(12);
	cout << N << '\t' << 4.0 * nHit / double(N) << endl;

	return 0;
}                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             Sobol.h                                                                                             0100644 0000765 0000144 00000002120 07313667256 011363  0                                                                                                    ustar   peter                           users                                                                                                                                                                                                                  //
// Published under the Gnu Public License (GPL)
//
*/



//#ifndef INCLUDES_Sobol
//#define INCLUDES_Sobol

//#include <stdlib.h>

/* maximum allowed space dimension */
//#define SOBOL_MAX_DIMENSION 40

/* bit count; assumes sizeof(int) >= 32-bit */
//#define SOBOL_BIT_COUNT 30

/* prototypes for generator type functions */

/* Sobol generator state.
 *   sequence_count       = number of calls with this generator
 *   last_numerator_vec   = last generated numerator vector
 *   last_denominator_inv = 1/denominator for last numerator vector
 *   v_direction          = direction number table
 */
/*
struct sobol_state_t;
int sobol_init(sobol_state_t * state, unsigned int dimension);
int sobol_get(sobol_state_t * state, unsigned int dimension, double * v);

struct sobol_state_t
{
  unsigned int  sequence_count;
  double        last_denominator_inv;
  int           last_numerator_vec[SOBOL_MAX_DIMENSION];
  int           v_direction[SOBOL_BIT_COUNT][SOBOL_MAX_DIMENSION];

  sobol_state_t()
  {
  };

  sobol_state_t(const unsigned int d)
  {
    sobol_init( this, d);
  };
};


*/
//#endif                                                                                                                                                                                                                                                                                                                                                                                                                                                Sobol.C                                                                                             0100644 0000765 0000144 00000012127 07313667211 011315  0                                                                                                    ustar   peter                           users                                                                                                                                                                                                                  // (C) Peter Schmitteckert
// Published under the Gnu Public License (GPL)
//

/* Author: G. Jungman
 * RCS:    $Id: sobol.c,v 1.5 2001/05/06 18:09:49 bjg Exp $
 */
/* Implementation for Sobol generator.
 * See
 *   [Bratley+Fox, TOMS 14, 88 (1988)]
 *   [Antonov+Saleev, USSR Comput. Maths. Math. Phys. 19, 252 (1980)]
 */

// adapted version for Linux-Magazin article
// Peter Schmitteckert, 6 / 2001

//#include "Sobol.h"

/* primitive polynomials in binary encoding
 */
/*

static const int primitive_polynomials[SOBOL_MAX_DIMENSION] =
{
  1,     3,   7,  11,  13,  19,  25,  37,  59,  47,
  61,   55,  41,  67,  97,  91, 109, 103, 115, 131,
  193, 137, 145, 143, 241, 157, 185, 167, 229, 171,
  213, 191, 253, 203, 211, 239, 247, 285, 369, 299
};
*/


/* degrees of the primitive polynomials */
/*
static const int degree_table[SOBOL_MAX_DIMENSION] =
{
  0, 1, 2, 3, 3, 4, 4, 5, 5, 5,
  5, 5, 5, 6, 6, 6, 6, 6, 6, 7,
  7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
  7, 7, 7, 7, 7, 7, 7, 8, 8, 8
};
*/

/* initial values for direction tables, following
 * Bratley+Fox, taken from [Sobol+Levitan, preprint 1976]
 */

/*
 static const int v_init[8][SOBOL_MAX_DIMENSION] =
{
  {
    0, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1
  },
  {
    0, 0, 1, 3, 1, 3, 1, 3, 3, 1,
    3, 1, 3, 1, 3, 1, 1, 3, 1, 3,
    1, 3, 1, 3, 3, 1, 3, 1, 3, 1,
    3, 1, 1, 3, 1, 3, 1, 3, 1, 3
  },
  {
    0, 0, 0, 7, 5, 1, 3, 3, 7, 5,
    5, 7, 7, 1, 3, 3, 7, 5, 1, 1,
    5, 3, 3, 1, 7, 5, 1, 3, 3, 7,
    5, 1, 1, 5, 7, 7, 5, 1, 3, 3
  },
  {
    0,  0,  0,  0,  0,  1,  7,  9, 13, 11,
    1,  3,  7,  9,  5, 13, 13, 11,  3, 15,
    5,  3, 15,  7,  9, 13,  9,  1, 11,  7,
    5, 15,  1, 15, 11,  5,  3,  1,  7,  9
  },
  {
     0,  0,  0,  0,  0,  0,  0,  9,  3, 27,
    15, 29, 21, 23, 19, 11, 25,  7, 13, 17,
     1, 25, 29,  3, 31, 11,  5, 23, 27, 19,
    21,  5,  1, 17, 13,  7, 15,  9, 31,  9
  },
  {
     0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
     0,  0,  0, 37, 33,  7,  5, 11, 39, 63,
    27, 17, 15, 23, 29,  3, 21, 13, 31, 25,
     9, 49, 33, 19, 29, 11, 19, 27, 15, 25
  },
  {
     0,   0,  0,  0,  0,  0,    0,  0,  0,   0,
     0,   0,  0,  0,  0,  0,    0,  0,  0,  13,
    33, 115, 41, 79, 17,  29, 119, 75, 73, 105,
     7,  59, 65, 21,  3, 113,  61, 89, 45, 107
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0,  0,  0,
    0, 0, 0, 0, 0, 0, 0, 0,  0,  0,
    0, 0, 0, 0, 0, 0, 0, 0,  0,  0,
    0, 0, 0, 0, 0, 0, 0, 7, 23, 39
  }
};
*/

/*

int sobol_init(sobol_state_t * s_state, unsigned int dimension)
{
  unsigned int i_dim;
  int j, k;
  int ell;

  if(dimension < 1 || dimension > SOBOL_MAX_DIMENSION) {
    return -1;
  }

  // Initialize direction table in dimension 0.
  for(k=0; k<SOBOL_BIT_COUNT; k++) s_state->v_direction[k][0] = 1;

  // Initialize in remaining dimensions.
  for(i_dim=1; i_dim<dimension; i_dim++) {

    const int poly_index = i_dim;
    const int degree_i = degree_table[poly_index];
    int includ[8];

    // Expand the polynomial bit pattern to separate
    // components of the logical array includ[].
    //
    int p_i = primitive_polynomials[poly_index];
    for(k = degree_i-1; k >= 0; k--) {
      includ[k] = ((p_i % 2) == 1);
      p_i /= 2;
    }

    // Leading elements for dimension i come from v_init[][].
    for(j=0; j<degree_i; j++) s_state->v_direction[j][i_dim] = v_init[j][i_dim];

    // Calculate remaining elements for this dimension,
    // as explained in Bratley+Fox, section 2.
    //
    for(j=degree_i; j<SOBOL_BIT_COUNT; j++) {
      int newv = s_state->v_direction[j-degree_i][i_dim];
      ell = 1;
      for(k=0; k<degree_i; k++) {
        ell *= 2;
    	if(includ[k]) newv ^= (ell * s_state->v_direction[j-k-1][i_dim]);
      }
      s_state->v_direction[j][i_dim] = newv;
    }
  }

  // Multiply columns of v by appropriate power of 2.
  ell = 1;
  for(j=SOBOL_BIT_COUNT-1-1; j>=0; j--) {
    ell *= 2;
    for(i_dim=0; i_dim<dimension; i_dim++) {
      s_state->v_direction[j][i_dim] *= ell;
    }
  }

  // 1/(common denominator of the elements in v_direction)
  s_state->last_denominator_inv = 1.0 /(2.0 * ell);

  // final setup
  s_state->sequence_count = 0;
  for(i_dim=0; i_dim<dimension; i_dim++)
  	s_state->last_numerator_vec[i_dim] = 0;

  return 0;
}
*/


/*
int sobol_get(sobol_state_t * s_state, unsigned int dimension, double * v)
{
  // sobol_state_t * s_state = (sobol_state_t *) state;

  unsigned int i_dimension;

  // Find the position of the least-significant zero in count.
  int ell = 0;
  int c = s_state->sequence_count;
  while(1) {
    ++ell;
    if((c % 2) == 1) c /= 2;
    else break;
  }

  // Check for exhaustion.
  if(ell > SOBOL_BIT_COUNT)
  	return -2; // FIXME: good return code here

  for(i_dimension=0; i_dimension<dimension; i_dimension++) {
    const int direction_i     = s_state->v_direction[ell-1][i_dimension];
    const int old_numerator_i = s_state->last_numerator_vec[i_dimension];
    const int new_numerator_i = old_numerator_i ^ direction_i;
    s_state->last_numerator_vec[i_dimension] = new_numerator_i;
    v[i_dimension] = new_numerator_i * s_state->last_denominator_inv;
  }

  s_state->sequence_count++;

  return 0;
}
*/

/*                                                                                                                                                                                                                                                                                                                                                                                                                                         Rand1.plt                                                                                           0100644 0000765 0000144 00000000562 07313634644 011625  0                                                                                                    ustar   peter                           users                                                                                                                                                                                                                  set yrange [2.45 : 2.65]
set nologscale
plot "dat0" us 1:4 title "MonteCarlo" w l, \
	"dat1" us 1:4 title "MonteSobol" w l, \
	 2.5583668440554294676 title "exakt" w l


# plot "DistRand.dat" us 2:3 w p 1 7

# set xlabel "Anzahl Iterationen"
# set ylabel "Genauigkeit"
# plot "SobolMio.dat" us 1:(abs($5)) title "MonteSobol" w l, 2*x**(-2.0 / 3.0) title "~ x^(-2/3)" w l


*/