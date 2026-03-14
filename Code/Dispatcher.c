/* Dispatcher.c -- dispatcher for windows and for modeless dialogs */
/* Created 5/23/93 7:23 PM by AppMaker */

#include <Types.h>
#include <Quickdraw.h>
#include <Controls.h>
#include <Dialogs.h>
#include <Events.h>
#include <Lists.h>
#include <Menus.h>
#include <TextEdit.h>
#include "MainWindow.h"
#include "HarmonicAnalysis.h"
#include "Globals.h"
#include "Dispatcher.h"

/*----------*/
void DoIdle (void)
{
} /*DoIdle*/

/*----------*/
void OpenWindows	(Str255			fName,
					 short			vRefNum,
					 short			fRefNum)
{

	OpenMainWindow (fName, vRefNum, fRefNum);
	OpenHarmonicAnalysis (fName, vRefNum, fRefNum);
	
} /*OpenWindows*/

/*----------*/
void CloseCurWindow (void)
{
	switch (cur->windowKind) {
		case WMainWindow:
				CloseMainWindow ();
			break;
		case WHarmonicAnalysis:
				CloseHarmonicAnalysis ();
			break;
		
	} /*switch*/
} /*CloseCurWindow*/

/*----------*/
void DoControl 		(ControlHandle	whichControl,
					 short 			whichPart,
					 Point 			where)
{
	switch (cur->windowKind) {
		case WMainWindow:
				ControlMainWindow (whichControl, whichPart, where);
			break;
		case WHarmonicAnalysis:
				ControlHarmonicAnalysis (whichControl, whichPart, where);
			break;
		
	} /*switch*/
} /*DoControl*/

/*----------*/
void MouseInContent	(Point		where,
					 short		modifiers)
{
	switch (cur->windowKind) {
		case WMainWindow:
				MouseInMainWindow (where, modifiers);
			break;
		case WHarmonicAnalysis:
				MouseInHarmonicAnalysis (where, modifiers);
			break;
		
	} /*switch*/
} /*MouseInContent*/

/*----------*/
void TypeInWindow	(char	ch)
{
	switch (cur->windowKind) {
		case WMainWindow:
				TypeInMainWindow (ch);
			break;
		case WHarmonicAnalysis:
				TypeInHarmonicAnalysis (ch);
			break;
		
	} /*switch*/
} /*TypeInWindow*/

/*----------*/
void UpdateContent (void)
{
	switch (cur->windowKind) {
		case WMainWindow:
				UpdateMainWindow ();
			break;
		case WHarmonicAnalysis:
				UpdateHarmonicAnalysis ();
			break;
		
	} /*switch*/
} /*UpdateContent*/

/*----------*/
void ActivateContent (Boolean	activate)
{
	switch (cur->windowKind) {
		case WMainWindow:
				ActivateMainWindow (activate);
			break;
		case WHarmonicAnalysis:
				ActivateHarmonicAnalysis (activate);
			break;
		
	} /*switch*/
} /*ActivateContent*/

/*----------*/
void ResizeContent (void)
{
	switch (cur->windowKind) {
		case WMainWindow:
				ResizeMainWindow ();
			break;
		case WHarmonicAnalysis:
				ResizeHarmonicAnalysis ();
			break;
		
	} /*switch*/
} /*ResizeContent*/

/*----------*/
pascal void ScrollWindow	(short		newValue,
							 short		oldValue)
{
	switch (cur->windowKind) {
		case WMainWindow:
				ScrollMainWindow (newValue, oldValue);
			break;
		case WHarmonicAnalysis:
				ScrollHarmonicAnalysis (newValue, oldValue);
			break;

	} /*switch*/
} /*ScrollWindow*/

/*----------*/
void InitModelessDialogs (void)
{
	
} /*InitModelessDialogs*/

/*----------*/
void CloseModelessDialog (DialogPtr		whichDialog)
{
	
} /*CloseModelessDialog*/

/*----------*/
Boolean FilterModeless	(DialogPtr		whichDialog,
						 EventRecord	*event,
						 short			*itemHit)
{
	
	return (false);
} /*FilterModeless*/

/*----------*/
void DoModelessItem		(DialogPtr		whichDialog,
						 short			itemNr)
{
	
} /*DoModelessItem*/

/* Dispatcher */
