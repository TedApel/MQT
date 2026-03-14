/* HarmonicAnalysis.c */
/* Created 5/23/93 7:23 PM by AppMaker */

#include <Types.h>
#include <Quickdraw.h>
#include <Controls.h>
#include <Dialogs.h>
#include <Events.h>
#include <Lists.h>
#include <Menus.h>
#include <Resources.h>
#include <TextEdit.h>
#include <ToolUtils.h>
#include "ResourceDefs.h"
#include "Globals.h"
#include "Miscellany.h"
#include "Scrolling.h"
#include "WindowAids.h"
#include "MQT03Data.h"
#include "HarmonicAnalysis.h"

#define HarmonicNumberLabel	1 
#define FrequencyInHzLabel	2 
#define FrequencyInCentsLabel	3 
#define ClosestRatioLabel	4 
#define Line5			5 
#define Line6			6 


/*----------*/
void OpenHarmonicAnalysis	(Str255		fName,
						 short		vRefNum,
						 short		fRefNum)
{
	WindowPtr		newWindow;
	Rect			bounds;

	newWindow = GetWindow (HarmonicAnalysisID);
	if (fName [0] != 0) {
		SetWTitle (newWindow, fName);
	}
	SetPort (newWindow);
	SetNewInfo (newWindow);
	cur->vScroll = nil;
	cur->hScroll = nil;
	cur->fileNum	= fRefNum;
	cur->volNum		= vRefNum;
	cur->dirty		= false;
	cur->filename	= NewString (fName);
	cur->windowKind = WHarmonicAnalysis;
	((WindowPeek) curWindow)->windowKind = userKind + WHarmonicAnalysis;
	cur->witlHandle = GetResource ('Witl', HarmonicAnalysisID);
	cur->wictHandle = GetResource ('Wict', HarmonicAnalysisID);

	
	cur->text = nil;


} /*OpenHarmonicAnalysis*/

/*----------*/
void CloseHarmonicAnalysis	(void)
{
	
	DisposHandle ((Handle) cur->filename);
	DiscardInfo (curWindow);
} /*CloseHarmonicAnalysis*/

/*----------*/
void ControlHarmonicAnalysis  (ControlHandle		whichControl,
						 short				whichPart,
						 Point				where)
{
	Rect			bounds;

	
} /*ControlHarmonicAnalysis*/

/*----------*/
void MouseInHarmonicAnalysis	(Point		where,
						 short		modifiers)
{
	Rect			bounds;

	
} /*MouseInHarmonicAnalysis*/

/*----------*/
void TypeInHarmonicAnalysis   (char		ch)
{
	if (cur->text == nil) {
		SysBeep (1);
	} else {
		TEKey (ch, cur->text);
		cur->dirty = true;
	}
} /*TypeInHarmonicAnalysis*/

/*----------*/
void UpdateHarmonicAnalysis (void)
{
	Rect			bounds;

	SetWFont (HarmonicNumberLabel);
	GetWRect (HarmonicNumberLabel, &bounds);
	TextIDBox (129, bounds);
	SetWFont (FrequencyInHzLabel);
	GetWRect (FrequencyInHzLabel, &bounds);
	TextIDBox (130, bounds);
	SetWFont (FrequencyInCentsLabel);
	GetWRect (FrequencyInCentsLabel, &bounds);
	TextIDBox (131, bounds);
	SetWFont (ClosestRatioLabel);
	GetWRect (ClosestRatioLabel, &bounds);
	TextIDBox (132, bounds);
	GetWRect (Line5, &bounds);
	DrawGrayLine (bounds);
	GetWRect (Line6, &bounds);
	DrawGrayLine (bounds);
	
} /*UpdateHarmonicAnalysis*/

/*----------*/
void ActivateHarmonicAnalysis	(Boolean	activate)
{
	
} /*ActivateHarmonicAnalysis*/

/*----------*/
void ResizeHarmonicAnalysis	(void)
{
	/* application-specific code to resize items in window */
} /*ResizeHarmonicAnalysis*/

/*----------*/
pascal void ScrollHarmonicAnalysis	(short		newValue,
						 		 short		oldValue)
{
	/* application-specific code to scroll window */
} /*ScrollHarmonicAnalysis*/

/* HarmonicAnalysis */
