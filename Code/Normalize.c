/* Normalize.c -- Modal dialog */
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
#include "Normalize.h"

#define ProcessButton	1 
#define CancelButton	2 
#define NormalizePhaseOnAllTracksLabel	3 


/*----------*/
Boolean GetNormalize (NormalizeRec		*Normalize)
{
	DialogPtr		theDialog;
	GrafPtr			savePort;
	Boolean			result;
	Boolean			done;
	short			itemNr;
	register NormalizeRecPtr	info;

	GetPort (&savePort);
	InitCursor ();
	theDialog = GetNewDialog (NormalizeID, nil, (WindowPtr) -1L);
	SetPort (theDialog);
	info = Normalize;
	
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
} /*GetNormalize*/

/* Normalize */
