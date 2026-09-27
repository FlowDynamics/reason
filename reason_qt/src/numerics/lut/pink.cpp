// $Author: drv2sh $
// $Date: 2004/02/27 16:35:57 $
// $Id: pink.cpp,v 1.1 2004/02/27 16:35:57 drv2sh Exp $
// $Name:  $
// $Revision: 1.1 $
// $State: Exp $
// $Source: c:/borland/c.60/_repository/2d-duesle/lut/pink.cpp,v $
//---------------------------------------------------------------------------

#ifdef __BORLANDC__
#include <vcl.h>
#endif

#pragma hdrstop

#include "pink.h"

#ifdef __BORLANDC__
#include "fortify.h"
#endif

//---------------------------------------------------------------------------

#pragma package(smart_init)

void pink(double val, double *c)
{
	int i;
	double cg[3], ch[3];

    double x;

	gray(val,cg);
	hot(val,ch);

	for (i=0; i<3; i++)
    {
        x = (2.*cg[i] + ch[i])/3.;

        if (x<0.)
        {
         //   MessageDlg("LUT is negative: send message and files to volker.drewes@de.bosch.com",mtInformation,TMsgDlgButtons()<<mbOK,0);
            x *= -1.;
        };
		c[i] = sqrt(x);
    };
};


 