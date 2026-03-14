/* CrossSynthesis.c -- Modal dialog */
/* Created 5/23/93 7:20 PM by AppMaker */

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
#include "CrossSynthesis.h"

#define ProcessButton	1 
#define CancelButton	2 
#define Field3			3 
#define InitialAmplitudeLabel	4 
#define Line5			5 
#define AmplitudeWeightingLabel	6 
#define FrequencyWeightingLabel	7 
#define FinalAmplitudeLabel	8 
#define Field9			9 
#define InitialFrequencyLabel	10 
#define FinalFrequencyLabel	11 
#define Field12			12 
#define Field13			13 
#define Label14			14 
#define Label15			15 
#define Label16			16 
#define Label17			17 

Str255	ampWeightN;
Str255	freqWeightN;
Str255	ampWeightEndN;
Str255	freqWeightEndN;


/*----------*/
Boolean GetCrossSynthesis (CrossSynthesisRec	*CrossSynthesis)
{
	DialogPtr		theDialog;
	GrafPtr			savePort;
	Boolean			result;
	Boolean			done;
	short			itemNr;
	register CrossSynthesisRecPtr	info;

	GetPort (&savePort);
	InitCursor ();
	theDialog = GetNewDialog (CrossSynthesisID, nil, (WindowPtr) -1L);
	SetPort (theDialog);
	info = CrossSynthesis;
	SetDText (Field3, info->Field3Text);
	SetUserItem (Line5, (ProcPtr) &LineItem);
	SetDText (Field9, info->Field9Text);
	SetDText (Field12, info->Field12Text);
	SetDText (Field13, info->Field13Text);
	
	ShowWindow (theDialog);
	OutlineButton (1);
	done = false;
	while (!done) {
		
		MovableDialog ((ModalFilterProcPtr)StandardFilter, &itemNr);
		switch (itemNr) {
			case ProcessButton:
					result = true;
					done = true;
					CrossSyn();
						
				break;
			case CancelButton:
					result = false;
					done = true;
				break;
			case Field3:
					GetDText (itemNr, info->Field3Text);
					GetDText (itemNr, ampWeightN);
					GetDText (itemNr, ampWeightEndN);
				break;
			case Field9:
					GetDText (itemNr, info->Field9Text);
				break;
			case Field12:
					GetDText (itemNr, info->Field12Text);
					GetDText (itemNr, freqWeightN);
				break;
			case Field13:
					GetDText (itemNr, info->Field13Text);
					GetDText (itemNr, freqWeightEndN);
				break;
			
		} /* switch */
	} /* while */
	
	DisposDialog (theDialog);
	SetPort (savePort);
	return (result);
} /*GetCrossSynthesis*/

/* CrossSynthesis */
