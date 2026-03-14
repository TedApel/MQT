/*
*
*
*
*									MQT
*							Copyright 1993	Ted Apel
*
*							ConvertTrackIndex.c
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


TrackIndexer()
	{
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
			
				for (i=0; i < ( (short) theListPtr->numPeaks); i++)
					{

								
					((*((*theListPtr).peakInfoArray+i)).nextPeakIndex) = 
							((*((*theListPtr).peakInfoArray+i)).nextPeakIndex+indexIncrease);
							
							
				if ( ((*((*theListPtr).peakInfoArray+i)).nextPeakIndex) == 1 )
					{
					((*((*theListPtr).peakInfoArray+i)).nextPeakIndex) = 0;
					};
					
					/*			attempt at decreasing top peak down one	
					
				if ( i == ( (short) theListPtr->numPeaks-1) )
					{
						((*((*theListPtr).peakInfoArray+i)).nextPeakIndex) = 0;
					};
					
					
					
					*/
					
					
					
					}		
					
					
					
					
				++frameOut;
				theListPtr = theListPtr->nextFrame;
				
				
			
			}	
			
			
			
			
			
		}		/*	End of PeakIndexer	*/
		
			
