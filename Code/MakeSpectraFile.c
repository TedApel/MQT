/* MakeSpectraFile.c -- Modal dialog */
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
#include "MakeSpectraFile.h"

#define AnalyzeButton	1 
#define CancelButton	2 
#define AnalyzeMQFileForATypicalHLabel	3 


/*----------*/
Boolean GetMakeSpectraFile (MakeSpectraFileRec	*MakeSpectraFile)
{
	DialogPtr		theDialog;
	GrafPtr			savePort;
	Boolean			result;
	Boolean			done;
	short			itemNr;
	register MakeSpectraFileRecPtr	info;

	GetPort (&savePort);
	InitCursor ();
	theDialog = GetNewDialog (MakeSpectraFileID, nil, (WindowPtr) -1L);
	SetPort (theDialog);
	info = MakeSpectraFile;
	
	ShowWindow (theDialog);
	OutlineButton (1);
	done = false;
	while (!done) {
		
		MovableDialog ((ModalFilterProcPtr)StandardFilter, &itemNr);
		switch (itemNr) {
			case AnalyzeButton:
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
} /*GetMakeSpectraFile*/

/* MakeSpectraFile */
