/*
*
*
*
*									MQT
*							Copyright 1993	Ted Apel
*
*							Convert To Text File Using ANSI
*/


#include <stdio.h>
#include <ctype.h>
#include "midifile.h"

FILE *TextFile;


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
	
	double	extbirthThreshold;
	
	
	Point			myPoint;
	SFReply			reply;
	long 			bytecount;
	
	
	myPoint.h = 0x0040;
	myPoint.v = 0x0040;
	
	SFPutFile (myPoint, "\pSave Current MQ Text File as:", "\p", NULL, &reply);
	

	
	p2cstr(reply.fName);
	
	TextFile = fopen((char *)reply.fName,"w");
	
	
	fprintf(TextFile, "%hd\n", fileFormatNumber);
	
	fprintf(TextFile, "%hd\n", headerLength);

	fprintf(TextFile, "%f\n", (float)birthThreshold);
	fprintf(TextFile, "%f\n", (float)peakAmplitudeRange);
	fprintf(TextFile, "%f\n", (float)trackAmplitudeHysteresis);
	fprintf(TextFile, "%f\n", (float)mainLobeWidth);
	fprintf(TextFile, "%f\n", (float)sideLobeLevel);
	fprintf(TextFile, "%f\n", (float)analysisFrameLength);
	fprintf(TextFile, "%ld\n", originalNumSamples);
	fprintf(TextFile, "%f\n", (float)sampleRate);
	fprintf(TextFile, "%f\n\n", (float)frequencyDrift);


	StartBusyCursor(128);
		
	theListPtr = theListHead;
	
		while(frameOut != (frameCount-1)) 
			{
			
				fprintf(TextFile, "\n%d\n\n", ((*theListPtr).numPeaks) );

				
				for (i=0; i < ( (short) theListPtr->numPeaks); i++)
					{
					
					SpinCursor();
					
			fprintf(TextFile, "%f\t", ((*((*theListPtr).peakInfoArray+i)).magnitude) );

			fprintf(TextFile, "%f\t", ((*((*theListPtr).peakInfoArray+i)).frequency) );
			
			fprintf(TextFile, "%f\t", ((*((*theListPtr).peakInfoArray+i)).phase) );
			
			fprintf(TextFile, "%d\n", ((*((*theListPtr).peakInfoArray+i)).nextPeakIndex) );
			
			
			/*	
			fprintf(TextFile, "\t");	
			fprintf(TextFile, "\t");
			fprintf(TextFile, "\t");
			*/ 
			
					}		
			
				++frameOut;
				theListPtr = theListPtr->nextFrame;	
				
			}	
				
			StopBusyCursor();
		


		
				FlushVol(0, reply.vRefNum);
		FSClose(fRefNum);
	
		
	}	/*		End of SaveText	*/
	