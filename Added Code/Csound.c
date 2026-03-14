/*
*
*
*						MQT
*					CopyRight	1993	Ted Apel
*
*					Csound.sco FILE OUT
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
	extern		short	fRefNum;
	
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


CsoundOut()
	
	{
	
short	note;
short	velocity;
double	toCsoundFrequency;
double	toCsoundVelocity;
double	startTime;

double	duration;

	
	short frameOut = 0;
	short i;
	short numWritten;
	
	
	
	Str255 	textMag;
	Str255	textFreq;
	Str255	textPhase;
	Str255	textNext;
	Str255	textPeaks;
	Str255	textNote;
	Str255	textVelocity;
	Str255	textStartTime;
	Str255	textEndTime;
	Str255	textDuration;
	
	
	Point			myPoint;
	SFReply			reply;
	long 			bytecount;
	
	myPoint.h = 0x0040;
	myPoint.v = 0x0040;
	
	SFPutFile (myPoint, "\pSave Current Csound Score File as:", "\p", NULL, &reply);
	Create(reply.fName,reply.vRefNum, 'MSWD', 'TEXT');
	FSOpen(reply.fName, reply.vRefNum, &fRefNum);


		StartBusyCursor(128);
		
		
		/*	Initialize Duration	*/
		
		
		startTime = 0;
		duration = analysisFrameLength;
		
			theListPtr = theListHead;
	
	
				/*		WRITE HEADER		*/
					
					bytecount = 14;
					FSWrite(fRefNum, &bytecount, "f1 0 2048 10 1");
										bytecount = 1;
					FSWrite ( fRefNum, &bytecount, "\r");
					
					
					
					/*	Write Tempo	
					
					bytecount = 1;
					FSWrite ( fRefNum, &bytecount, "\r");
					bytecount = 4;
					FSWrite( fRefNum, &bytecount, "t 0 ");
					
					PtoCstr(pasAnalysisFrameLength);
					bytecount	= 	8;	
					FSWrite( fRefNum, &bytecount, &pasAnalysisFrameLength );	
	
					bytecount = 1;
					FSWrite ( fRefNum, &bytecount, "\r");
					
					*/
					
				
		while(frameOut != (frameCount-1)) 
			{
		
		for (i=0; ((i <= 16)&&(i <( (short) theListPtr->numPeaks) )); i++)
					
			{
						
				if(((*((*theListPtr).peakInfoArray+i)).magnitude) != 0)
						{
							
						
						SpinCursor();
						
						
					bytecount = 2;
					FSWrite( fRefNum, &bytecount, "i1");
						
					bytecount = 1;
					FSWrite ( fRefNum, &bytecount, "\t");
						
					bytecount = 8;
					FixToString(startTime, textStartTime);
					PtoCstr(textStartTime);
					FSWrite( fRefNum, &bytecount, &textStartTime );
						
					bytecount = 1;
					FSWrite ( fRefNum, &bytecount, "\t");
					
					bytecount = 8;
					FixToString(duration, textDuration);
					PtoCstr(&textDuration);
					FSWrite( fRefNum, &bytecount, &textDuration );
						
					bytecount = 1;
					FSWrite ( fRefNum, &bytecount, "\t");
					
					bytecount = 8;
					((*((*theListPtr).peakInfoArray+i)).magnitude) =
								(((*((*theListPtr).peakInfoArray+i)).magnitude)*10000);
					
					FixToString(((*((*theListPtr).peakInfoArray+i)).magnitude), textMag);
					PtoCstr(&textMag);
					FSWrite( fRefNum, &bytecount,&textMag	);
				
					bytecount = 1;
					FSWrite ( fRefNum, &bytecount, "\t");
					
					bytecount = 10;
					FixToString(((*((*theListPtr).peakInfoArray+i)).frequency), textFreq);
					PtoCstr(textFreq);
					FSWrite( fRefNum, &bytecount, &textFreq	);
					bytecount = 1;
					FSWrite ( fRefNum, &bytecount, "\r");
		
		
		
						}	/* 	End of If loop	*/
		
					}		/*	End of For Loop	*/
					
					
					startTime += duration;
					++frameOut;
					theListPtr = theListPtr->nextFrame;
				
			}	/*	End of While	*/
			
				bytecount = 1;
				FSWrite ( fRefNum, &bytecount, "e");
					
					
				StopBusyCursor();
				
				
}	/*		End of midiOut	*/
	
	