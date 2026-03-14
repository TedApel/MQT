/*
*
*
*
*									MQT
*							Copyright 1993	Ted Apel
*
*							Convert To Text File
*/




#include <Types.h>
#include <Quickdraw.h>
#include <Controls.h>
#include <Dialogs.h>
#include <Events.h>
#include <Lists.h>
#include <Menus.h>
#include <TextEdit.h>
#include <Desk.h>
#include <Packages.h>
#include <ToolUtils.h>
#include "ResourceDefs.h"
#include "Dispatcher.h"
#include "Miscellany.h"
#include "Globals.h"
#include "MQT03Data.h"
#include "FileM.h"


	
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
	
	
extern	short frameCount;

	
SaveText()
	{
	short frameOut = 0;
	short i;
	short numWritten;
	
	
	Str255 	textMag;
	Str255	textFreq;
	Str255	textPhase;
	Str255	textNext;
	Str255	textPeaks;
	
	
	Point			myPoint;
	SFReply			reply;
	long 			bytecount;
	
	
	myPoint.h = 0x0040;
	myPoint.v = 0x0040;
	
	SFPutFile (myPoint, "\pSave Current MQ Text File as:", "\p", NULL, &reply);
	Create(reply.fName,reply.vRefNum, 'ttxt', 'TEXT');
	FSOpen(reply.fName, reply.vRefNum, &fRefNum);
				
	/*				Write Header		*/
	
	StartBusyCursor(128);
	

	bytecount = 5;
	FSWrite( fRefNum, &bytecount, &pasFileFormatNumber);
	
	bytecount = 1;
	FSWrite ( fRefNum, &bytecount, "\r");
	
	bytecount	= 	4;	
	FSWrite( fRefNum, &bytecount, &pasHeaderLength );
	
	bytecount = 1;
	FSWrite ( fRefNum, &bytecount, "\r");
	
	PtoCstr(pasBirthThreshold);
	bytecount	= 	12;	
	FSWrite( fRefNum, &bytecount, &pasBirthThreshold );

	bytecount = 1;
	FSWrite ( fRefNum, &bytecount, "\r");
	
	PtoCstr(pasPeakAmplitudeRange);
	bytecount	= 	12;	
	FSWrite( fRefNum, &bytecount, &pasPeakAmplitudeRange );	
	
	bytecount = 1;
	FSWrite ( fRefNum, &bytecount, "\r");
			
	PtoCstr(pasTrackAmplitudeHysteresis);
	bytecount	= 	11;	
	FSWrite( fRefNum, &bytecount, &pasTrackAmplitudeHysteresis );	
	
	bytecount = 1;
	FSWrite ( fRefNum, &bytecount, "\r");
	
	
	bytecount	= 	12;	
	FSWrite( fRefNum, &bytecount, &pasMainLobeWidth );	
	
	bytecount = 1;
	FSWrite ( fRefNum, &bytecount, "\r");
			
	PtoCstr(pasSideLobeLevel);
	bytecount	= 	12;	
	FSWrite( fRefNum, &bytecount, &pasSideLobeLevel );
	
	bytecount = 1;
	FSWrite ( fRefNum, &bytecount, "\r");
	
	PtoCstr(pasAnalysisFrameLength);
	bytecount	= 	12;	
	FSWrite( fRefNum, &bytecount, &pasAnalysisFrameLength );	
	
	bytecount = 1;
			FSWrite ( fRefNum, &bytecount, "\r");
	
	PtoCstr(pasOriginalNumSamples);
	bytecount	= 	12;	
	FSWrite( fRefNum, &bytecount, &pasOriginalNumSamples );
	
	bytecount = 1;
			FSWrite ( fRefNum, &bytecount, "\r");
	
	PtoCstr(pasSampleRate);
	bytecount	= 	12;	
	FSWrite( fRefNum, &bytecount, &pasSampleRate );	
	
	bytecount = 1;
			FSWrite ( fRefNum, &bytecount, "\r");
			
	PtoCstr(pasFrequencyDrift);
	bytecount	= 	12;	
	FSWrite( fRefNum, &bytecount, &pasFrequencyDrift );
	
		
	bytecount = 1;
			FSWrite ( fRefNum, &bytecount, "\r");
	
		
	theListPtr = theListHead;
	
		while(frameOut != (frameCount-1)) 
			{
			
			
			bytecount = 1;
			FSWrite ( fRefNum, &bytecount, "\r");
			
			bytecount = 1;
			FSWrite ( fRefNum, &bytecount, "\r");
			
			
	
			bytecount = 2;
			NumToString(((*theListPtr).numPeaks), textPeaks);
			PtoCstr(textPeaks);
			FSWrite( fRefNum, &bytecount, &textPeaks);
	
			
			bytecount = 1;
			FSWrite ( fRefNum, &bytecount, "\r");	
		
		
				for (i=0; i < ( (short) theListPtr->numPeaks); i++)
					{
					
					SpinCursor();
					
					bytecount = 1;
					FSWrite ( fRefNum, &bytecount, "\r");
					
					bytecount = 9;
					FixToString(((*((*theListPtr).peakInfoArray+i)).magnitude), textMag);
					PtoCstr(&textMag);
					FSWrite( fRefNum, &bytecount,&textMag	);
					
					bytecount = 1;
					FSWrite ( fRefNum, &bytecount, "\t");
			
					bytecount = 9;
					FixToString(((*((*theListPtr).peakInfoArray+i)).frequency), textFreq);
					PtoCstr(textFreq);
					FSWrite( fRefNum, &bytecount, &textFreq	);
					
					bytecount = 1;
					FSWrite ( fRefNum, &bytecount, "\t");
					
			if (((*((*theListPtr).peakInfoArray+i)).phase) >= 0)
					{
					
					bytecount = 1;
					FSWrite (fRefNum, &bytecount, "+");
					
					
					bytecount  = 9;
					FixToString(((*((*theListPtr).peakInfoArray+i)).phase), textPhase);
					PtoCstr(&textPhase);
					FSWrite( fRefNum, &bytecount,&textPhase);
					
					}
					
					else
					
					{
					bytecount  = 9;
					FixToString(((*((*theListPtr).peakInfoArray+i)).phase), textPhase);
					PtoCstr(&textPhase);
					FSWrite( fRefNum, &bytecount,&textPhase);
					
					}
					
					
					bytecount = 1;
					FSWrite ( fRefNum, &bytecount, "\t");
					
							
					bytecount = 2;
					NumToString(((*((*theListPtr).peakInfoArray+i)).nextPeakIndex), textNext);
					PtoCstr(textNext);
					FSWrite( fRefNum, &bytecount, &textNext);
					
					
					bytecount = 1;
					FSWrite ( fRefNum, &bytecount, "\t");
					
				
					
					}		
					
				
					
					
				++frameOut;
				theListPtr = theListPtr->nextFrame;
				
				
				
			}	
				
			StopBusyCursor();
		
		
				FlushVol(0, reply.vRefNum);
		FSClose(fRefNum);
	
		
	}	/*		End of SaveText	*/
	