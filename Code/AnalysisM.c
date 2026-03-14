/* AnalysisM.c */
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
#include "AnalysisM.h"


static void		DoFindHarmonicRatios (void);

/*----------*/
void InitAnalysisM ()
{
} /*InitAnalysisM*/

/*----------*/
static void DoFindHarmonicRatios (void)
{

GetScaleInfo();

} /*DoFindHarmonicRatios*/

/*----------*/
void DoAnalysis	(short		itemNr)
{
	switch (itemNr) {
		case AnalysisFindHarmonicRatios:
				DoFindHarmonicRatios ();
			break;
		
	} /*switch*/
} /*DoAnalysis*/

/* Analysis */
