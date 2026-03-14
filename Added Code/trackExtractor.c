/*
*
*
*
*									MQT
*							Copyright 1993	Ted Apel
*
*							Track Extractor.c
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





	short	indexIncrease;
	
	
	struct	frameList	*theListPtr2;
	
	/*		Declaritations for TrackExtraction	*/
	

	short endFrame = 1000;
	short	n;
	short	t;
	
	struct	trackInfo
		{
		long	startTime;
		double	Amplitude;
		double	Frequency;
		};
		
	struct	trackList
		{
		short	numFrames;
		struct	trackInfo 	*trackInfoArray;
		struct	trackList	*nextTrack;
		};
		
	struct	trackList	*theTrackListHead;
	struct	trackList	*theTrackListPtr;
	struct	trackList	*tempTrackListPtr;
	
	
TrackExtractor()
	{
	
	short frameOut = 0;
	short  frane;
	
	short i;
	short numWritten;
	
	Point			myPoint;
	SFReply			reply;
	long 			bytecount;
	

	
	
	/*		End of TrackExtraction declarations	*/
	
	
	theListPtr = theListHead;
	
	indexIncrease = 1;
	
while(frameOut != (frameCount-1)) 
	{
			
	for (i=0; i < ( (short) theListPtr->numPeaks); i++)
		{
			n = i;
			endFrame = 500;
			
			 /*	If A new track starts	*/
				 
				 
			if( ((*((*theListPtr).peakInfoArray+i)).nextPeakIndex) != 0 && 
				(((*((*theListPtr).peakInfoArray+i)).magnitude) = 0))
					{
					frane = frameOut;
							
					t = 0;
					n = i;
							
					theListPtr2 = theListPtr;
							
					/*	Find peaks in track	*/
				
						while(frane != endFrame)
							{

							/*	assign peak to new data structure	*/
							
							/*	Assign new time */
							((*((*theTrackListPtr).trackInfoArray+t)).startTime)
								 = frane;
																		 
							/*	Assign	new frequency	*/
							((*((*theTrackListPtr).trackInfoArray+t)).Frequency)
								 = ((*((*theListPtr2).peakInfoArray+n)).frequency);
						
							/*	Assign new amplitude	*/
							((*((*theTrackListPtr).trackInfoArray+t)).Amplitude)
									= ((*((*theListPtr2).peakInfoArray+n)).magnitude);
						
							/*	End assigning Peak to new track data structure	*/
							
								n = ((*((*theListPtr2).peakInfoArray+n)).nextPeakIndex);
								t++;  /*	advance to next peak in track structure */
								theListPtr2 = theListPtr2->nextFrame;
							
							
								if(n = 0)	{frane = endFrame;} /*	If at end of track */
									
									
							}	/*	end of while loop	*/
							
					}	/*	End of if loop	*/
						
			}	/*	End of for loop	*/	
				
				++frameOut;
				theListPtr = theListPtr->nextFrame;
				
		}	/*	End of while loop	*/
			
}		/*	End of trackExtractor	*/
		
		
		
		
		
		

trackOut()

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
	
	SFPutFile (myPoint, "\pSave Current MQ Track File as:", "\p", NULL, &reply);
	Create(reply.fName,reply.vRefNum, 'ttxt', 'TEXT');
	FSOpen(reply.fName, reply.vRefNum, &fRefNum);
			
		
	theListPtr = theListHead;
	
		while(frameOut != (frameCount-1)) 
			{
	
			bytecount = 2;
			NumToString(((*theListPtr).numPeaks), textPeaks);
			PtoCstr(textPeaks);
			FSWrite( fRefNum, &bytecount, &textPeaks);
	
			
			bytecount = 1;
			FSWrite ( fRefNum, &bytecount, "\r");	
		
		
				for (i=0; i < ( (short) theTrackListPtr->numFrames); i++)
					{
					
					bytecount = 1;
					FSWrite ( fRefNum, &bytecount, "\r");
					
					bytecount = 9;
					FixToString(((*((*theTrackListPtr).trackInfoArray+i)).Amplitude), textMag);
					PtoCstr(&textMag);
					FSWrite( fRefNum, &bytecount,&textMag	);
					
					bytecount = 1;
					FSWrite ( fRefNum, &bytecount, "\t");
			
					bytecount = 12;
					FixToString(((*((*theTrackListPtr).trackInfoArray+i)).Frequency), textFreq);
					PtoCstr(textFreq);
					FSWrite( fRefNum, &bytecount, &textFreq	);
	
					bytecount = 1;
					FSWrite ( fRefNum, &bytecount, "\t");
		
				
					
					}		
					
				++frameOut;
				theListPtr = theListPtr->nextFrame;
				
			}	
				
		
				FlushVol(0, reply.vRefNum);
				FSClose(fRefNum);

}

