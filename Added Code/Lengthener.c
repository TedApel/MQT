/*
*
*
*
*									MQT
*							Copyright 1993	Ted Apel
*
*							Lengthener.c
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


Lengthen()
	{
	
	
	
	float	tempAmp [99];
	float	tempFreq [99];
	float	tempPhase [99];
	short	tempIndex [99];
	
	
	
	
	short frameOut = 0;
	short i;
	short numWritten;
	
	Point			myPoint;
	SFReply			reply;
	long 			bytecount;
	
	short	indexIncrease;
	
	
	theListPtr = theListHead;
	
	
	indexIncrease = 1;
	

	
		while(frameOut != (frameCount-1)) 
			{
			
			
		for (i=0; i< 99; i++)
	{
	tempAmp [i] = 0;
	tempFreq [i] = 0;
	tempPhase [i] = 0;
	tempIndex [i] = 0;
	}
	
			
		for (i=0; i< ( (short) theListPtr->numPeaks); i++)
	{
	
	SpinCursor();

	tempAmp [i]= theListPtr->peakInfoArray[i].magnitude;
	tempFreq [i]= theListPtr->peakInfoArray[i].frequency;
	tempPhase [i]= theListPtr->peakInfoArray[i].phase;
	tempIndex [i]= theListPtr->peakInfoArray[i].nextPeakIndex;
	
	}	/*	End of for loop	*/
						
				++frameOut;
				theListPtr = theListPtr->nextFrame;
			
			
			if(theListPtr->nextFrame != NULL) 
			
			{
			
			
	for (i=0; i< ( (short) theListPtr->numPeaks); i++)
	{
	
	SpinCursor();

	theListPtr->peakInfoArray[i].magnitude= theListPtr->peakInfoArray[i].magnitude;
	theListPtr->peakInfoArray[i].frequency= theListPtr->peakInfoArray[i].frequency;
	theListPtr->peakInfoArray[i].phase= theListPtr->peakInfoArray[i].phase;
	theListPtr->peakInfoArray[i].nextPeakIndex= theListPtr->peakInfoArray[i].nextPeakIndex;
	
	}	/*	End of for loop	*/
						
		++frameOut;
		theListPtr = theListPtr->nextFrame;
		
	for (i=0; i< ( (short) theListPtr->numPeaks); i++)
	{
	
	SpinCursor();

	theListPtr->peakInfoArray[i].magnitude 		=tempAmp [i];
	theListPtr->peakInfoArray[i].frequency 		=tempFreq [i];
	theListPtr->peakInfoArray[i].phase 			=tempPhase [i];
	theListPtr->peakInfoArray[i].nextPeakIndex	=theListPtr->peakInfoArray[i].nextPeakIndex;
	
	}	/*	End of for loop	*/
		
				++frameOut;
				theListPtr = theListPtr->nextFrame;
			
			}	
			
		}
	
	}		/*	End of Lengthen	*/
		
			
