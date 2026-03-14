/* AboutStartup.c -- Modal dialog */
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
#include "AboutStartup.h"

#define OKButton		1 
#define MQTLabel		2 
#define McAulayQuatieriTransformeLabel	3 
#define TedApeltheodoreapeldartmoLabel	4 
#define Version10Label	5 


/*----------*/
Boolean GetAboutStartup (AboutStartupRec	*AboutStartup)
{
	DialogPtr		theDialog;
	GrafPtr			savePort;
	Boolean			result;
	Boolean			done;
	short			itemNr;
	register AboutStartupRecPtr	info;

	GetPort (&savePort);
	InitCursor ();
	theDialog = GetNewDialog (AboutStartupID, nil, (WindowPtr) -1L);
	SetPort (theDialog);
	info = AboutStartup;
	
	ShowWindow (theDialog);
	OutlineButton (1);
	done = false;
	while (!done) {
		
		ModalDialog (StandardFilter, &itemNr);
		switch (itemNr) {
			case OKButton:
					result = true;
					done = true;
				break;
			
		} /* switch */
	} /* while */
	
	DisposDialog (theDialog);
	SetPort (savePort);
	return (result);
} /*GetAboutStartup*/

/* AboutStartup */
