/* TrackIndex.c -- Modal dialog */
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
#include "TrackIndex.h"

#define ProcessButton	1 
#define CancelButton	2 
#define ChangeTrackIndexLabel	3 
#define Field4			4 
#define EachLabel		5 
#define Field6			6 
#define framesLabel		7 


/*----------*/
Boolean GetTrackIndex (TrackIndexRec	*TrackIndex)
{
	DialogPtr		theDialog;
	GrafPtr			savePort;
	Boolean			result;
	Boolean			done;
	short			itemNr;
	register TrackIndexRecPtr	info;

	GetPort (&savePort);
	InitCursor ();
	theDialog = GetNewDialog (TrackIndexID, nil, (WindowPtr) -1L);
	SetPort (theDialog);
	info = TrackIndex;
	SetDText (Field4, info->Field4Text);
	SetDText (Field6, info->Field6Text);
	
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
			case Field4:
					GetDText (itemNr, info->Field4Text);
				break;
			case Field6:
					GetDText (itemNr, info->Field6Text);
				break;
			
		} /* switch */
	} /* while */
	
	DisposDialog (theDialog);
	SetPort (savePort);
	return (result);
} /*GetTrackIndex*/

/* TrackIndex */
