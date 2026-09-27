// $Author: drv2sh $
// $Date: 2004/02/27 16:35:58 $
// $Id: rainbow.cpp,v 1.1 2004/02/27 16:35:58 drv2sh Exp $
// $Name:  $
// $Revision: 1.1 $
// $State: Exp $
// $Source: c:/borland/c.60/_repository/2d-duesle/lut/rainbow.cpp,v $
//---------------------------------------------------------------------------


#pragma hdrstop

#include "rainbow.h"

#ifdef __BORLANDC__
#include "fortify.h"
#endif

//---------------------------------------------------------------------------

#pragma package(smart_init)

void rainbow(double val, double *c)
{
	double n, r, g, b;

	n = 1./5.;

	if (val<=n)
	{
		r = 0.;
		g = 0.;
		b = val/n;
	};

	if ((val>n)&&(val<=2*n))
	{
		r = 0.;
		g = (val - n)/n;
		b = 1.;
	};

	if ((val>2*n)&&(val<=(int)3*n))
	{
		r = 0.;
		g = 1.;
		b = 1. - (val - 2*n)/n;
	};

	if ((val>3*n)&&(val<=4*n))
	{
		r = (val - 3*n)/n;
		g = 1.;
		b = 0.;
	};

	if ((val>4*n)&&(val<=5*n))
	{
		r = 1.;
		g = 1. - (val - 4*n)/n;
		b = 0.;
	};

	if ((val>5*n)&&(val<=1.))
	{
		r = 1.;
		g = 0.;
		b = 0.;
	};

	c[0] = r;
	c[1] = g;
	c[2] = b;
};

