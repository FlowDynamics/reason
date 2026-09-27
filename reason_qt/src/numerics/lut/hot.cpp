// $Author: drv2sh $
// $Date: 2004/02/27 16:35:56 $
// $Id: hot.cpp,v 1.1 2004/02/27 16:35:56 drv2sh Exp $
// $Name:  $
// $Revision: 1.1 $
// $State: Exp $
// $Source: c:/borland/c.60/_repository/2d-duesle/lut/hot.cpp,v $
//---------------------------------------------------------------------------


#pragma hdrstop

#include "hot.h"

#ifdef __BORLANDC__
#include "fortify.h"
#endif

//---------------------------------------------------------------------------

#pragma package(smart_init)

void hot(double val, double *c)
{
	double n, r, g, b;

	n = 3./8.;

	if (val<=n)
	{
		r = val/n;
		g = 0.;
		b = 0.;
	};

	if ((val>n)&&(val<=2*n))
	{
    	r = 1.;
		g = (val - n)/n;
		b = 0.;
	};

	if (val>2*n)
	{
		r = 1.;
		g = 1.;
		b = (val - 2*n)/n;
	};

	c[0] = r;
	c[1] = g;
	c[2] = b;
};

