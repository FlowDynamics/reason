// $Author: drv2sh $
// $Date: 2004/02/27 16:35:58 $
// $Id: red.cpp,v 1.1 2004/02/27 16:35:58 drv2sh Exp $
// $Name:  $
// $Revision: 1.1 $
// $State: Exp $
// $Source: c:/borland/c.60/_repository/2d-duesle/lut/red.cpp,v $
//---------------------------------------------------------------------------


#pragma hdrstop

#include "red.h"

#ifdef __BORLANDC__
#include "fortify.h"
#endif

//---------------------------------------------------------------------------

#pragma package(smart_init)

void red(double val, double *c)
{
	c[0] = val;
	c[1] = 0.;
	c[2] = 0.;
};

