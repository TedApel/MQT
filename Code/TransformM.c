/* TransformM.c */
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
#include "CrossSynthesis.h"
#include "TransformM.h"


static void		DoReharmonize (void);
static void		DoNormalizePhase (void);
static void		DoLengthen (void);
static void		DoChangeTrackIndex (void);

/*----------*/
void InitTransformM ()
{
} /*InitTransformM*/

/*----------*/
static void DoCrossSynthesis (void)
{
	CrossSynthesisRec	CrossSynthesisInfo;
	register CrossSynthesisRecPtr	info;

	info = &CrossSynthesisInfo;
	/*initialize CrossSynthesis info*/
	info->Field3Text [0] = 0;
	info->Field9Text [0] = 0;
	info->Field12Text [0] = 0;
	info->Field13Text [0] = 0;
	
	if (GetCrossSynthesis (&CrossSynthesisInfo)) {
		/*use CrossSynthesis info*/
	}
} /*DoCrossSynthesis*/

/*----------*/
static void DoReharmonize (void)
{

Harmonizer();


} /*DoReharmonize*/

/*----------*/
static void DoNormalizePhase (void)
{

Phaser();


} /*DoNormalizePhase*/

/*----------*/
static void DoLengthen (void)
{

Lengthen();


} /*DoLengthen*/

/*----------*/
static void DoChangeTrackIndex (void)
{

TrackIndexer();

} /*DoChangeTrackIndex*/

/*----------*/
void DoTransform	(short		itemNr)
{
	switch (itemNr) {
		case TransformCrossSynthesis:
				DoCrossSynthesis ();
			break;
		case TransformReharmonize:
				DoReharmonize ();
			break;
		case TransformNormalizePhase:
				DoNormalizePhase ();
			break;
		case TransformLengthen:
				DoLengthen ();
			break;
		case TransformChangeTrackIndex:
				DoChangeTrackIndex ();
			break;
		
	} /*switch*/
} /*DoTransform*/

/* Transform */
