/* TuningRatios.c -- Modal dialog */
/* Created 5/23/93 7:21 PM by AppMaker */

#include <Types.h>
#include <Quickdraw.h>
#include <Controls.h>
#include <Dialogs.h>
#include <Events.h>
#include <Lists.h>
#include <Menus.h>
#include <TextEdit.h>
#include "ResourceDefs.h"
#include "Miscellany.h"
#include "DialogAids.h"
#include "WindowAids.h"
#include "TuningRatios.h"

#define OKButton		1 
#define CancelButton	2 
#define FindLabel		3 
#define FindFrequenciesRadio	4 
#define FindCentsRadio	5 
#define FindHarmonicNumberRadio	6 
#define FindRatiosRadio	7 


/*----------*/
Boolean GetTuningRatios (TuningRatiosRec	*TuningRatios)
{
	DialogPtr		theDialog;
	GrafPtr			savePort;
	Boolean			result;
	Boolean			done;
	short			itemNr;
	register TuningRatiosRecPtr	info;

	GetPort (&savePort);
	InitCursor ();
	theDialog = GetNewDialog (TuningRatiosID, nil, (WindowPtr) -1L);
	SetPort (theDialog);
	info = TuningRatios;
	SetRadio (FindFrequenciesRadio, info->FindFrequenciesChoice);
	
	ShowWindow (theDialog);
	OutlineButton (1);
	done = false;
	while (!done) {
		
		MovableDialog ((ModalFilterProcPtr)StandardFilter, &itemNr);
		switch (itemNr) {
			case OKButton:
					result = true;
					done = true;
				break;
			case CancelButton:
					result = false;
					done = true;
				break;
			case FindFrequenciesRadio:
			case FindCentsRadio:
			case FindHarmonicNumberRadio:
			case FindRatiosRadio:
					DoRadio (FindFrequenciesRadio, itemNr, &info->FindFrequenciesChoice);
				break;
			
		} /* switch */
	} /* while */
	
	DisposDialog (theDialog);
	SetPort (savePort);
	return (result);
} /*GetTuningRatios*/

/* TuningRatios */
