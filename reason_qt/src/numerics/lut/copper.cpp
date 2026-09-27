// $Author: drv2sh $
// $Date: 2004/02/27 16:35:55 $
// $Id: copper.cpp,v 1.1 2004/02/27 16:35:55 drv2sh Exp $
// $Name:  $
// $Revision: 1.1 $
// $State: Exp $
// $Source: c:/borland/c.60/_repository/2d-duesle/lut/copper.cpp,v $
//---------------------------------------------------------------------------


#pragma hdrstop

#include "copper.h"
#include "math.h"

#ifdef __BORLANDC__
#include "fortify.h"
#endif

//---------------------------------------------------------------------------

#pragma package(smart_init)

void copper(double val, double *c)
{
	double cg[3];

	gray(val,cg);


	c[0] = 1.;
      	c[1] = 1.;
	c[2] = 1.;

        if (1.2500*cg[0]<1.) c[0] = 1.2500*cg[0];
        if (1.7812*cg[1]<1.) c[1] = 1.7812*cg[1];
        if (1.4975*cg[2]<1.) c[2] = 1.4975*cg[2];
        /*
	c[0] = min(1.,1.2500*cg[0]);
      	c[1] = min(1.,0.7812*cg[1]);
	c[2] = min(1.,0.4975*cg[2]);
        */
};


 