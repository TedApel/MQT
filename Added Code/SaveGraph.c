/*
*
*
*
*									MQT
*							Copyright 1993	Ted Apel
*
*							Convert To Excel File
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

	
SaveGraph()
	{
	short frameOut = 0;
	short i;
	short numWritten;
	
	
	Str255 	textMag;
	Str255	textFreq;
	Str255	textPhase;
	Str255	textNext;
	Str255	textPeaks;
	Str255	FrameNumber;
	
	Point			myPoint;
	SFReply			reply;
	long 			bytecount;
	
	
	myPoint.h = 0x0040;
	myPoint.v = 0x0040;
	
	SFPutFile (myPoint, "\pSave Current MQ Excel File as:", "\p", NULL, &reply);
	Create(reply.fName,reply.vRefNum, 'ttxt', 'TEXT');
	FSOpen(reply.fName, reply.vRefNum, &fRefNum);
			
	theListPtr = theListHead;
	
		while(frameOut != (frameCount-1)) 
			{
			
			
				for (i=0; i < ( (short) theListPtr->numPeaks); i++)
					{
					
					
					bytecount = 9;
					FixToString(((*((*theListPtr).peakInfoArray+i)).magnitude), textMag);
					PtoCstr(&textMag);
					FSWrite( fRefNum, &bytecount,&textMag	);
				
					bytecount = 1;
					FSWrite ( fRefNum, &bytecount, "\t");
			
					bytecount = 12;
					FixToString(((*((*theListPtr).peakInfoArray+i)).frequency), textFreq);
					PtoCstr(textFreq);
					FSWrite( fRefNum, &bytecount, &textFreq	);
					
					bytecount = 1;
					FSWrite ( fRefNum, &bytecount, "\t");
					
					bytecount = 2;
					NumToString(frameOut+1, FrameNumber);
					PtoCstr(FrameNumber);
					FSWrite( fRefNum, &bytecount, &FrameNumber);
					
					bytecount = 1;
					FSWrite ( fRefNum, &bytecount, "\r");
					
					
					}		
					
				++frameOut;
				theListPtr = theListPtr->nextFrame;
				
			}	
				
		
				FlushVol(0, reply.vRefNum);
				FSClose(fRefNum);
	
		
	}	/*		End of SaveText	*/
	