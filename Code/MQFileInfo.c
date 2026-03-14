/* MQFileInfo.c -- Modal one-shot dialog */
/* Created 4/23/93 8:37 PM by AppMaker */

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
#include "MQFileInfo.h"

#define OKButton		1 
#define FileFormatNumberLabel	2 
#define HeaderLengthLabel	3 
#define BirthThresholdLabel	4 
#define PeakAmplitudeRangeLabel	5 
#define TrackAmplitudeHysteresisLabel	6 
#define MainLobeWidthOfAnalysisWiLabel	7 
#define SideLobeLevelOfAnalysisWiLabel	8 
#define AnalysisFrameLengthLabel	9 
#define OriginalNumberOfSamplesLabel	10 
#define AnalysisSampleRateLabel	11 
#define FrequencyDriftLabel	12 
#define ErrorLabel		13 
#define ErrorLabel2		14 
#define ErrorLabel3		15 
#define ErrorLabel4		16 
#define ErrorLabel5		17 
#define ErrorLabel6		18 
#define ErrorLabel7		19 
#define ErrorLabel8		20 
#define ErrorLabel9		21 
#define ErrorLabel10		22 
#define ErrorLabel11		23 




	Str255 	pasFileFormatNumber;
	Str255	pasHeaderLength;
	Str255	pasBirthThreshold;
	Str255	pasPeakAmplitudeRange;
	Str255	pasTrackAmplitudeHysteresis;
	Str255	pasMainLobeWidth;
	Str255	pasSideLobeLevel;
	Str255	pasAnalysisFrameLength;
	Str255	pasOriginalNumSamples;
	Str255	pasSampleRate;
	Str255	pasFrequencyDrift;
	
	
static void DoOKButton (void);

/*----------*/
static void DoOKButton (void)
{
} /*DoOKButton*/

/*----------*/
void GetMQFileInfo (MQFileInfoRec	*MQFileInfo)
{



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
	
	extern		Str255 	pasFileFormatNumber;
	extern		Str255	pasHeaderLength;
	extern		Str255	pasBirthThreshold;
	extern		Str255	pasPeakAmplitudeRange;
	extern		Str255	pasTrackAmplitudeHysteresis;
	extern		Str255	pasMainLobeWidth;
	extern		Str255	pasSideLobeLevel;
	extern		Str255	pasAnalysisFrameLength;
	extern		Str255	pasOriginalNumSamples;
	extern		Str255	pasSampleRate;
	extern		Str255	pasFrequencyDrift;
	
	
	Str255	pascurEOF;
	
	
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
	register MQFileInfoRecPtr	info;



	extern		short	fRefNum;
	long curEOF;

	NumToString(fileFormatNumber, pasFileFormatNumber);
	NumToString(headerLength, pasHeaderLength);
	FixToString(birthThreshold, pasBirthThreshold);
	FixToString(peakAmplitudeRange, pasPeakAmplitudeRange);
	FixToString(trackAmplitudeHysteresis, pasTrackAmplitudeHysteresis);
	FixToString(mainLobeWidth, pasMainLobeWidth);
	FixToString(sideLobeLevel, pasSideLobeLevel);
	FixToString(analysisFrameLength, pasAnalysisFrameLength);
	FixToString(originalNumSamples, pasOriginalNumSamples);
	FixToString(sampleRate, pasSampleRate);
	FixToString(frequencyDrift, pasFrequencyDrift);
	
	
	FixToString(curEOF, pascurEOF);

	
	
	
	GetEOF(fRefNum, &curEOF);
		
		
		








	GetPort (&savePort);
	InitCursor ();
	theDialog = GetNewDialog (MQFileInfoID, nil, (WindowPtr) -1L);
	SetPort (theDialog);
	info = MQFileInfo;
	
	
	
	
	
	
	/*============================ Write Header InFo to Screen ===========*/

	GetDItem(theDialog, 13, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, pasFileFormatNumber);
	
	GetDItem(theDialog, 14, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, pasHeaderLength);
	
	GetDItem(theDialog, 15, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, pasBirthThreshold);
	
	GetDItem(theDialog, 16, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, pasPeakAmplitudeRange);
	
	GetDItem(theDialog, 18, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, pasTrackAmplitudeHysteresis);
	
	GetDItem(theDialog, 17, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, pasMainLobeWidth);
	
	GetDItem(theDialog, 19, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, pasSideLobeLevel);
	
	GetDItem(theDialog, 20, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, pasAnalysisFrameLength);
	
	GetDItem(theDialog, 21, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, pasOriginalNumSamples);
	
	GetDItem(theDialog, 22, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, pasSampleRate);
	
	GetDItem(theDialog, 23, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, pasFrequencyDrift);
	
	
	
	ShowWindow (theDialog);
	
	MovableDialog ((ModalFilterProcPtr)StandardFilter, &itemNr);
	switch (itemNr) {
		case OKButton:
				DoOKButton ();
			break;
		
	} /* switch */
	
	
	
	
	DisposDialog (theDialog);
	SetPort (savePort);
} /*GetMQFileInfo*/

/* MQFileInfo */
