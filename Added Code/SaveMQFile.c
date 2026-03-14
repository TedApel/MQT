/*
*
*
*
*
*								MQT
*						Copyright 1993	Ted Apel	
*
*						SaveMQFile.c
*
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


void SaveMQFile ()

	{
	
	double	*toWrite;
	short	*toWriteShort;
	

	Point			myPoint;
	SFReply			reply;
	long 			bytecount;
	
	Str255		*buffPtr;
	double		*buffPtr2;
	long 		*buffPtr3;
	
	
	short frameOut = 0;
	short i;
	short numWritten;
	
	
	myPoint.h = 0x0040;
	myPoint.v = 0x0040;
	
	SFPutFile (myPoint, "\pSave Current MQ File as:", "\p", NULL, &reply);
	Create(reply.fName,reply.vRefNum, 'LEMR', 'MQAN');
	FSOpen(reply.fName, reply.vRefNum, &fRefNum);
				
				
		StartBusyCursor(128);
		
	/*				Write Header		*/
	
	bytecount = 2;
	FSWrite( fRefNum, &bytecount, &fileFormatNumber);
	bytecount	= 	2;	
	FSWrite( fRefNum, &bytecount, &headerLength );
	bytecount	= 	12;	
	FSWrite( fRefNum, &bytecount, &birthThreshold );
	bytecount	= 	12;	
	FSWrite( fRefNum, &bytecount, &peakAmplitudeRange );	
	bytecount	= 	12;	
	FSWrite( fRefNum, &bytecount, &trackAmplitudeHysteresis );	
	bytecount	= 	12;	
	FSWrite( fRefNum, &bytecount, &mainLobeWidth );	
	bytecount	= 	12;	
	FSWrite( fRefNum, &bytecount, &sideLobeLevel );
	bytecount	= 	12;	
	FSWrite( fRefNum, &bytecount, &analysisFrameLength );	
	bytecount	= 	4;	
	FSWrite( fRefNum, &bytecount, &originalNumSamples );
	bytecount	= 	12;	
	FSWrite( fRefNum, &bytecount, &sampleRate );	
	bytecount	= 	12;	
	FSWrite( fRefNum, &bytecount, &frequencyDrift );
	
		
		
	
	theListPtr = theListHead;
	
		while(frameOut != (frameCount-1)) 
			{
			bytecount = 2;
			FSWrite( fRefNum, &bytecount, &((*theListPtr).numPeaks));
	
			
				for (i=0; i < ( (short) theListPtr->numPeaks); i++)
					{
					
						SpinCursor();
						
					bytecount = 4;
					FSWrite( fRefNum, &bytecount,
								&((*((*theListPtr).peakInfoArray+i)).magnitude)	);
								
					bytecount = 4;
					FSWrite( fRefNum, &bytecount, 
							&((*((*theListPtr).peakInfoArray+i)).frequency)	);
								
					bytecount  = 4;
					FSWrite( fRefNum, &bytecount,
								&((*((*theListPtr).peakInfoArray+i)).phase));
								
					bytecount = 2;
					FSWrite( fRefNum, &bytecount, 
								&((*((*theListPtr).peakInfoArray+i)).nextPeakIndex));
					}		
					
				++frameOut;
				theListPtr = theListPtr->nextFrame;
				
			}	
			StopBusyCursor();
			
		FlushVol(0, reply.vRefNum);
		FSClose(fRefNum);
	

	}	/*				END OF SaveMQFile	*/
