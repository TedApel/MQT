/* ScaleInfo.c -- Modal dialog */
/* Created 5/23/93 7:22 PM by AppMaker */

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
#include "ScaleInfo.h"

#define OKButton		1 
#define CancelButton	2 
#define FrequencyLabel	3 
#define FrequencyRatioLabel	4 
#define CentsLabel		5 
#define SixLabel		6 
#define SevenLabel		7 
#define EightLabel		8 
#define NineLabel		9 
#define TenLabel		10 
#define ElevenLabel		11 
#define ThirteenLabel	12 
#define FourteenLabel	13 
#define FifteenLabel	14 
#define SeventeenLabel	15 
#define EighteenLabel	16 
#define NineteenLabel	17 
#define TwentyoneLabel	18 
#define TwelveLabel		19 
#define SixteenLabel	20 
#define TwentyLabel		21 
#define TwentytwoLabel	22 
#define TwentyThreeLabel	23 
#define TwentyfourLabel	24 
#define TwentyfiveLabel	25 
#define twenysixLabel	26 
#define Line27			27 
#define x28Label		28 
#define x29Label		29 
#define x30Label		30 
#define x31Label		31 
#define x32Label		32 
#define x33Label		33 
#define x34Label		34 
#define x35Label		35 
#define x36Label		36 
#define x37Label		37 
#define x38Label		38 
#define x39Label		39 
#define x40Label		40 
#define x41Label		41 
#define x42Label		42 
#define x43Label		43 
#define x44Label		44 
#define x45Label		45 
#define x46Label		46 
#define x48Label		47 
#define x47Label		48 
#define Label49			49 
#define Label50			50 
#define Label51			51 
#define Label52			52 
#define Label53			53 
#define Label54			54 
#define Label55			55 
#define Label56			56 
#define Label57			57 
#define Label58			58 
#define Label59			59 
#define Label60			60 
#define Label61			61 
#define Label62			62 
#define Label63			63 
#define Label64			64 
#define Label65			65 
#define Label66			66 
#define Label67			67 
#define Label68			68 
#define Label69			69 
#define x70Label		70 
#define x71Label		71 
#define x72Label		72 
#define x73Label		73 
#define x74Label		74 
#define x75Label		75 
#define x76Label		76 
#define x77Label		77 
#define x78Label		78 
#define x79Label		79 
#define x80Label		80 
#define x81Label		81 
#define x82Label		82 
#define x83Label		83 
#define x85Label		84 
#define x86Label		85 
#define x87Label		86 
#define x88Label		87 
#define x90Label		88 
#define x89Label		89 
#define x84Label		90 
#define x91Label		91 
#define x92Label		92 
#define x93Label		93 
#define x94Label		94 
#define x95Label		95 
#define x96Label		96 
#define x97Label		97 
#define x98Label		98 
#define x99Label		99 
#define x100Label		100 
#define x101Label		101 
#define x102Label		102 
#define x103Label		103 
#define x104Label		104 
#define x105Label		105 
#define x106Label		106 
#define x107Label		107 
#define x108Label		108 
#define x109Label		109 
#define x110Label		110 
#define x111Label		111 


/*----------*/
Boolean GetScaleInfo (ScaleInfoRec		*ScaleInfo)
{
	DialogPtr		theDialog;
	GrafPtr			savePort;
	Boolean			result;
	Boolean			done;
	short			itemNr;
	register ScaleInfoRecPtr	info;

	GetPort (&savePort);
	InitCursor ();
	theDialog = GetNewDialog (ScaleInfoID, nil, (WindowPtr) -1L);
	SetPort (theDialog);
	info = ScaleInfo;
	SetUserItem (Line27, (ProcPtr) &LineItem);
	
	ShowWindow (theDialog);
	OutlineButton (1);
	done = false;
	while (!done) {
		
		MovableDialog ((ModalFilterProcPtr)StandardFilter, &itemNr);
		switch (itemNr) {
			case OKButton:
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
} /*GetScaleInfo*/

/* ScaleInfo */
