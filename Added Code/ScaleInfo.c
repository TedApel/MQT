/* ScaleInfo.c -- Modal dialog */
/* Created 2/28/93 7:32 PM by AppMaker */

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


	

extern		short				fileFormatNumber;	
extern		short				headerLength;	
extern		double				birthThreshold;
extern		double				peakAmplitudeRange;
extern		double				trackAmplitudeHysteresis;
extern		double				mainLobeWidth;
extern		double				sideLobeLevel;
extern		double				analysisFrameLength;
extern		long				originalNumSamples;
extern		double				sampleRate;
extern		double				frequencyDrift;
extern		short				fRefNum;
extern		short 				frameCount;

extern	struct peakInfo 
	{	
	float		magnitude;
	float 		frequency;
	float		phase;
	short		nextPeakIndex;
	};
	
extern	struct	frameList
	{
	short 		numPeaks;
	struct		peakInfo   		*peakInfoArray;
	struct		frameList		*nextFrame;
	};
	
	
extern	struct frameList	*theListHead;
extern	struct	frameList	*theListPtr;
extern	struct	frameList	*tempListPtr;
	



/*----------*/
Boolean GetScaleInfo (ScaleInfoRec		*ScaleInfo)
{



	short j;
	short	total;
	short	orig;
	short	base;
	short	temp;
	short   ar, br, cr, dr;
	short	analysisFrame;
	float  a;
	float	b;
	float	testAmp=0;
	float  numPeaksAnalysis;
	short 	frameOut = 0;
	short 	i;
	long 	bytecount;
	float	magArray[21];
	float	freqArray[21];
	float	ratioArray[21];
	short   numArray[21];
	short	denomArray[21];

	float	fundamental;
	
	Str255	pasFreqArray[21];
	Str255 	pasDenomArray[21];
	Str255	pasNumArray[21];
	
	
	short		*iType;
	Handle		*iHandle;
	Rect		*iRect;
	Str255		textStr;
	
	Rect	itemRect;
	Handle	itemHandle;
	short 	itemType;
	
	
	
	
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
	
	/*					Code Added 				*/
	

	
	
	/*	Pick Mid frame in MQ file	*/
	
	
	analysisFrame = frameCount/2;	
	
	
	i = 0;
	
	
	theListPtr = theListHead;
	
			
				for (i=0; i <=	( (short) theListPtr->numPeaks) ; i++)
					{			
					magArray[i]	 = 	((*((*theListPtr).peakInfoArray+i)).magnitude);
					freqArray[i] =	((*((*theListPtr).peakInfoArray+i)).frequency);
					}		
					
				++frameOut;
	
	
	/*	Assign Fundamental	*/
	
	fundamental = freqArray[0];
	
	
	/*	Octive Reduce	
	i = 0;
	
	for (i=0; i<=( (short) theListPtr->numPeaks); i++)
		{
		if (freqArray[i] > (fundamental*2)	&& freqArray[i] < (fundamental*4)	)
			{freqArray[i] = freqArray[i]/2;}
		
		if (freqArray[i] > (fundamental*4)	&& freqArray[i] < (fundamental*8)	)
			{freqArray[i] = freqArray[i]/4;}	
			
		if (freqArray[i] > (fundamental*8)	&& freqArray[i] < (fundamental*16)	)
			{freqArray[i] = freqArray[i]/8;}	
			
		if (freqArray[i] > (fundamental*16)	&& freqArray[i] < (fundamental*32)	)
			{freqArray[i] = freqArray[i]/16;}		
			
		if (freqArray[i] > (fundamental*32)	&& freqArray[i] < (fundamental*64)	)
			{freqArray[i] = freqArray[i]/32;}
			
		if (freqArray[i] > (fundamental*64)	&& freqArray[i] < (fundamental*128)	)
			{freqArray[i] = freqArray[i]/64;}	
			
		if (freqArray[i] > (fundamental*128)	&& freqArray[i] < (fundamental*256)	)
			{freqArray[i] = freqArray[i]/128;}	
			
		if (freqArray[i] > (fundamental*256)	&& freqArray[i] < (fundamental*512)	)
			{freqArray[i] = freqArray[i]/256;}
		}
	*/
	
	/*	Order list from Low to High	*/
	
	j = 0;
	
for (j = 2 ; j <= ( (short) theListPtr->numPeaks); j++)
	{
	a = magArray[j];
	b = freqArray[j];
	
	i = j-1;
	while (i > 0 && magArray[i] > a)
		{
		magArray[i+1]	=	magArray[i];
		freqArray[i+1]	= 	freqArray[i];
		
		i--;
		}
		
	magArray[i+1] = a;
	freqArray[i+1]= b;
	
	}
	
	
	
	/*	Make new array for Doing Ratios	*/
	
	i = 0;
	
	for (i = 0 ; i <= ( (short) theListPtr->numPeaks); i++)
		{
		
		ratioArray[i] = freqArray[i];
		
		}
		
				
	/*		Convert To ratio	*/
	i= 0;
	
	 	for (i = 0 ; i <= ( (short) theListPtr->numPeaks); i++)
	 	
	 	{
	 	
	 	ratioArray[i] = (ratioArray[i]/fundamental);

		}
	
	/*		Reduce ratio		*/
	
	i = 0;
	
	for (i = 0 ; i <= ( (short) theListPtr->numPeaks); i++)
	
	{
	
	orig = ar = (ratioArray[i] * base) + .5;
	br 	= base;
	
	
	if (ar > br)
		{
		temp = ar;
		ar = br;
		br = temp;
		}
	
	while(ar > 0)
		{
		cr = (br / ar);
		dr = br - ar * cr;
		br = ar;
		ar = dr;
		}
	
	if (br != 0)
	numArray[i] = orig / br;
	else
		numArray[i] = br;
		
		if (br != 0)
	denomArray[i] = base / br;
	else	
	denomArray[i] = br;
	
		
	}
	
		i = 0;
		for (i=0; i<=20; i++)
			{
			NumToString(denomArray[i], pasDenomArray[i]);
				}
		
		i = 0;
		for (i=0; i<=20; i++)
			{
			NumToString(numArray[i], pasNumArray[i]);
				}
	
		i = 0;
		for (i=0; i<=20; i++)
			{
			FixToString(freqArray[i], pasFreqArray[i]);
				}
				
			/*		Write to screen	*/		
	
		GetDItem(theDialog, 6, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasFreqArray[0]);
	
		GetDItem(theDialog, 7, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasFreqArray[1]);
		
		GetDItem(theDialog, 8, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasFreqArray[2]);
		
		GetDItem(theDialog, 9, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasFreqArray[3]);
		
		GetDItem(theDialog, 10, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasFreqArray[4]);
		
		GetDItem(theDialog, 11, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasFreqArray[5]);
		
		GetDItem(theDialog, 12, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasFreqArray[6]);
		
		GetDItem(theDialog, 13, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasFreqArray[7]);
		
		GetDItem(theDialog, 14, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasFreqArray[8]);
		
		GetDItem(theDialog, 15, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasFreqArray[9]);
		
		GetDItem(theDialog, 16, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasFreqArray[10]);
		
		GetDItem(theDialog, 17, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasFreqArray[11]);
		
		GetDItem(theDialog, 18, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasFreqArray[12]);
	
		GetDItem(theDialog, 19, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasFreqArray[13]);
		
		GetDItem(theDialog, 20, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasFreqArray[14]);
		
		GetDItem(theDialog, 21, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasFreqArray[15]);
		
		GetDItem(theDialog, 22, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasFreqArray[16]);
		
		GetDItem(theDialog, 23, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasFreqArray[17]);
		
		GetDItem(theDialog, 24, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasFreqArray[18]);
		
		GetDItem(theDialog, 25, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasFreqArray[19]);
		
		GetDItem(theDialog, 26, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasFreqArray[20]);
		
/*		Write Demom array to screen	*/



	
		GetDItem(theDialog, 70, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasDenomArray[0]);
	
		GetDItem(theDialog, 71, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasDenomArray[1]);
		
		GetDItem(theDialog, 72, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasDenomArray[2]);
		
		GetDItem(theDialog, 73, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasDenomArray[3]);
		
		GetDItem(theDialog, 74, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasDenomArray[4]);
		
		GetDItem(theDialog, 75, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasDenomArray[5]);
		
		GetDItem(theDialog, 76, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasDenomArray[6]);
		
		GetDItem(theDialog, 77, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasDenomArray[7]);
		
		GetDItem(theDialog, 78, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasDenomArray[8]);
		
		GetDItem(theDialog, 79, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasDenomArray[9]);
		
		GetDItem(theDialog, 80, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasDenomArray[10]);
		
		GetDItem(theDialog, 81, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasDenomArray[11]);
		
		GetDItem(theDialog, 82, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasDenomArray[12]);
	
		GetDItem(theDialog, 83, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasDenomArray[13]);
		
		GetDItem(theDialog, 84, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasDenomArray[14]);
		
		GetDItem(theDialog, 85, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasDenomArray[15]);
		
		GetDItem(theDialog, 86, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasDenomArray[16]);
		
		GetDItem(theDialog, 87, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &denomArray[17]);
		
		GetDItem(theDialog, 88, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasDenomArray[18]);
		
		GetDItem(theDialog, 89, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasDenomArray[19]);
		
		GetDItem(theDialog, 90, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasDenomArray[20]);
	
/*		Write Num array to screen	*/



		GetDItem(theDialog, 28, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasNumArray[0]);
	
		GetDItem(theDialog, 29, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasNumArray[1]);
		
		GetDItem(theDialog, 30, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasNumArray[2]);
		
		GetDItem(theDialog, 31, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasNumArray[3]);
		
		GetDItem(theDialog, 32, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasNumArray[4]);
		
		GetDItem(theDialog, 33, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasNumArray[5]);
		
		GetDItem(theDialog, 34, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasNumArray[6]);
		
		GetDItem(theDialog, 35, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasNumArray[7]);
		
		GetDItem(theDialog, 36, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasNumArray[8]);
		
		GetDItem(theDialog, 37, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasNumArray[9]);
		
		GetDItem(theDialog, 38, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasNumArray[10]);
		
		GetDItem(theDialog, 39, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasNumArray[11]);
		
		GetDItem(theDialog, 40, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasNumArray[12]);
	
		GetDItem(theDialog, 41, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasNumArray[13]);
		
		GetDItem(theDialog, 42, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasNumArray[14]);
		
		GetDItem(theDialog, 43, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasNumArray[15]);
		
		GetDItem(theDialog, 44, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasNumArray[16]);
		
		GetDItem(theDialog, 45, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasNumArray[17]);
		
		GetDItem(theDialog, 46, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasNumArray[18]);
		
		GetDItem(theDialog, 47, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasNumArray[19]);
		
		GetDItem(theDialog, 48, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, &pasNumArray[20]);

	/**********************************End of Added Code**************/
	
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
