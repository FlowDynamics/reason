// $Author: drv2sh $
// $Date: 2004/02/27 16:35:54 $
// $Id: bone.cpp,v 1.1 2004/02/27 16:35:54 drv2sh Exp $
// $Name:  $
// $Revision: 1.1 $
// $State: Exp $
// $Source: c:/borland/c.60/_repository/2d-duesle/lut/bone.cpp,v $
//---------------------------------------------------------------------------


#pragma hdrstop

#include "bone.h"

#ifdef __BORLANDC__
#include "fortify.h"
#endif

//---------------------------------------------------------------------------

#pragma package(smart_init)

void bone(double val, double *c)
{
	int i;
	double cg[3], ch[3];

	gray(val,cg);
	hot(val,ch);

	for (i=0; i<3; i++)
		c[i] = (7.*cg[i] + ch[2-i])/8.;
};

 