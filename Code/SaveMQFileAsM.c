/* SaveMQFileAsM.c */
/* Created 5/23/93 7:24 PM by AppMaker */

#include <Types.h>
#include <Quickdraw.h>
#include <Controls.h>
#include <Dialogs.h>
#include <Events.h>
#include <Lists.h>
#include <Menus.h>
#include <TextEdit.h>
#include "ResourceDefs.h"
#include "DoScrap.h"
#include "Globals.h"
#include "SaveMQFileAsM.h"


static void		DoLemurFile (void);
static void		DoTextFile (void);
static void		DoMIDIFile (void);
static void		DoCsoundFile (void);
static void		Dox3DGraphFile (void);

/*----------*/
void InitSaveMQFileAsM ()
{
} /*InitSaveMQFileAsM*/

/*----------*/
static void DoLemurFile (void)
{

SaveMQFile ();

} /*DoLemurFile*/

/*----------*/
static void DoTextFile (void)
{

SaveText();

} /*DoTextFile*/

/*----------*/
static void DoMIDIFile (void)
{

midiOut();
} /*DoMIDIFile*/

/*----------*/
static void DoCsoundFile (void)
{


CsoundOut();

} /*DoCsoundFile*/

/*----------*/
static void Dox3DGraphFile (void)
{


SaveGraph();

} /*Dox3DGraphFile*/

/*----------*/
void DoSaveMQFileAs	(short		itemNr)
{
	switch (itemNr) {
		case SaveMQFileAsLemurFile:
				DoLemurFile ();
			break;
		case SaveMQFileAsTextFile:
				DoTextFile ();
			break;
		case SaveMQFileAsMIDIFile:
				DoMIDIFile ();
			break;
		case SaveMQFileAsCsoundFile:
				DoCsoundFile ();
			break;
		case SaveMQFileAsx3DGraphFile:
				Dox3DGraphFile ();
			break;
		
	} /*switch*/
} /*DoSaveMQFileAs*/

/* SaveMQFileAs */
