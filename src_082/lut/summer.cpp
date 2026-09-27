// $Author: drv2sh $
// $Date: 2004/02/27 16:35:59 $
// $Id: summer.cpp,v 1.1 2004/02/27 16:35:59 drv2sh Exp $
// $Name:  $
// $Revision: 1.1 $
// $State: Exp $
// $Source: c:/borland/c.60/_repository/2d-duesle/lut/summer.cpp,v $
//---------------------------------------------------------------------------


#pragma hdrstop

#include "summer.h"

#ifdef __BORLANDC__
#include "fortify.h"
#endif

//---------------------------------------------------------------------------

#pragma package(smart_init)

void summer(double val, double *c)
{
	c[0] = val;
	c[1] = 0.5*(1.+val);
	c[2] = 0.4;
};
