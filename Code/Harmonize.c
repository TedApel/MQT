/* Harmonize.c -- Modal dialog */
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
#include "Harmonize.h"

#define ProcessButton	1 
#define CancelButton	2 
#define HarmonizeMQFileLabel	3 


/*----------*/
Boolean GetHarmonize (HarmonizeRec		*Harmonize)
{
	DialogPtr		theDialog;
	GrafPtr			savePort;
	Boolean			result;
	Boolean			done;
	short			itemNr;
	register HarmonizeRecPtr	info;

	GetPort (&savePort);
	InitCursor ();
	theDialog = GetNewDialog (HarmonizeID, nil, (WindowPtr) -1L);
	SetPort (theDialog);
	info = Harmonize;
	
	ShowWindow (theDialog);
	OutlineButton (1);
	done = false;
	while (!done) {
		
		MovableDialog ((ModalFilterProcPtr)StandardFilter, &itemNr);
		switch (itemNr) {
			case ProcessButton:
					result = true;
					done = true;
				break;
			case CancelButton:
					result = false;
					done = true;
				break;
			
		} /* switch */
	} /* while */
	
	DisposDialog (theDialog);
	SetPort (savePort);
	return (result);
} /*GetHarmonize*/

/* Harmonize */
