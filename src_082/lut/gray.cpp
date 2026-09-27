// $Author: drv2sh $
// $Date: 2004/02/27 16:35:56 $
// $Id: gray.cpp,v 1.1 2004/02/27 16:35:56 drv2sh Exp $
// $Name:  $
// $Revision: 1.1 $
// $State: Exp $
// $Source: c:/borland/c.60/_repository/2d-duesle/lut/gray.cpp,v $
//---------------------------------------------------------------------------


#pragma hdrstop

#include "gray.h"

#ifdef __BORLANDC__
#include "fortify.h"
#endif

//---------------------------------------------------------------------------

#pragma package(smart_init)

void gray(double val, double *c)
{
	c[0] = val;
	c[1] = val;
	c[2] = val;
};



