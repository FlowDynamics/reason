// $Author: drv2sh $
// $Date: 2004/02/27 16:35:56 $
// $Id: green.cpp,v 1.1 2004/02/27 16:35:56 drv2sh Exp $
// $Name:  $
// $Revision: 1.1 $
// $State: Exp $
// $Source: c:/borland/c.60/_repository/2d-duesle/lut/green.cpp,v $
//---------------------------------------------------------------------------


#pragma hdrstop

#include "green.h"

#ifdef __BORLANDC__
#include "fortify.h"
#endif

//---------------------------------------------------------------------------

#pragma package(smart_init)

void green(double val, double *c)
{
	c[0] = 0.;
	c[1] = val;
	c[2] = 0.;
};


 