// $Author: drv2sh $
// $Date: 2004/02/27 16:35:54 $
// $Id: blue.cpp,v 1.1 2004/02/27 16:35:54 drv2sh Exp $
// $Name:  $
// $Revision: 1.1 $
// $State: Exp $
// $Source: c:/borland/c.60/_repository/2d-duesle/lut/blue.cpp,v $
//---------------------------------------------------------------------------


#pragma hdrstop

#include "blue.h"

#ifdef __BORLANDC__
#include "fortify.h"
#endif

//---------------------------------------------------------------------------

#pragma package(smart_init)

void blue(double val, double *c)
{
    c[0] = 0.;
	c[1] = 0.;
	c[2] = val;
};

