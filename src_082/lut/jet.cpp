// $Author: drv2sh $
// $Date: 2004/02/27 16:35:57 $
// $Id: jet.cpp,v 1.1 2004/02/27 16:35:57 drv2sh Exp $
// $Name:  $
// $Revision: 1.1 $
// $State: Exp $
// $Source: c:/borland/c.60/_repository/2d-duesle/lut/jet.cpp,v $
//---------------------------------------------------------------------------


#pragma hdrstop

#include "jet.h"

#ifdef __BORLANDC__
#include "fortify.h"
#endif

//---------------------------------------------------------------------------

#pragma package(smart_init)

void jet(double val, double *c)
{
	int i;
	double n, x, y, e, r, g, b;

	n = 1./8.;

	if (val<=n)
	{
		r = 0.;
		g = 0.;
		b = 4.*val + 1./2.;
	};

	if ((val>n)&&(val<=3.*n))
    {
		r = 0.;
		g = 4.*val - 1./2.;
		b = 1.;
    };

	if ((val>3.*n)&&(val<=5.*n))
	{
		r = 4.*val - 3./2.;
		g = 1.;
		b = -4.*val + 5./2.;
	};

	if ((val>5.*n)&&(val<=7.*n))
	{
		r = 1.;
		g = -4.*val + 7./2.;
		b = 0.;
	};

    if ((val>7.*n)&&(val<=1.))
	{
		r = -4.*val + 9./2.;
		g = 0.;
		b = 0.;
	};

	c[0] = r;
	c[1] = g;
	c[2] = b;
};


