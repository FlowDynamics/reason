// $Author: drv2sh $
// $Date: 2004/02/27 16:35:54 $
// $Id: autumn.cpp,v 1.1 2004/02/27 16:35:54 drv2sh Exp $
// $Name:  $
// $Revision: 1.1 $
// $State: Exp $
// $Source: c:/borland/c.60/_repository/2d-duesle/lut/autumn.cpp,v $
//---------------------------------------------------------------------------


#pragma hdrstop

#include "autumn.h"

#ifdef __BORLANDC__
#include "fortify.h"
#endif

//---------------------------------------------------------------------------

#pragma package(smart_init)

void autumn(double val, double *c)
{
	c[0] = 1.;
	c[1] = val;
	c[2] = 0.;
};

 