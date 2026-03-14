/*
*
*
*
*									MQT
*							Copyright 1993	Ted Apel
*
*							Harmonizer.c
*/

#include <stdio.h>
#include <ctype.h>
#include "midifile.h"

FILE *HaFile;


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


Harmonizer()
{
	
	float	haFreq[49];
	float	tF;
	

	ProcPtr			NIL_FILE_FILTER;
	int				numTypes;
	SFTypeList		typeList;
	SFReply			reply;


	short frameOut = 0;
	short i;
	short j;
	short numWritten;
	
	Point			myPoint;
	long 			bytecount;
	
	short	indexIncrease;

	long		blockSize = 16384L;
	short		*buffPtr;
	double		*buffPtr2;
	long 		*buffPtr3;
	float		*buffPtr4;
	Str255		*buffPtr5;
	
	typeList[0] = 'TEXT';
	typeList[1] = 'TEXT';
	myPoint.h = 0x0040;
	myPoint.v = 0x0040;
	numTypes = 2;
	

	
	/*---------------------------Select Harmonic File ----------------*/
	
	SFGetFile(myPoint, NIL_FILE_FILTER,NULL, numTypes,typeList,NULL,&reply);

	p2cstr(reply.fName);
	
	HaFile = fopen((char *)reply.fName,"r");
	
/*--------------------------------------------------------------*/
	
	
	/*	temp code	
	tF = 0;
	
	for(j = 0; j <49; j++)
	{
	haFreq[j] = tF;
	tF = tF + 200;
	}
	*/
	
	/*-------------------Read File into Array--------------------------
	j = 0;
	
	for (j = 0; j < 48; j++)
	{
	
	fscanf(HaFile, "%f%*c", &haFreq+j);

	}
		*/

	/*-------------------------------------------------------------------
	
	
	
	theListPtr = theListHead;

	indexIncrease = 1;
	
		while(frameOut != (frameCount-1)) 
			{
			
				for (i=0; i < ( (short) theListPtr->numPeaks); i++)
					{
				
 for(j=0 ; j < 48; j++)
 	{
 		if( ((*((*theListPtr).peakInfoArray+i)).frequency) >= haFreq[j]  )
 			 {
 				if( ((*((*theListPtr).peakInfoArray+i)).frequency) <= haFreq[j+1] )				
 					{
 					((*((*theListPtr).peakInfoArray+i)).frequency) = haFreq[j];
 					}	
 				} 
 							
 			}
 
		}	
				*/	
					
					
					
	theListPtr = theListHead;

	indexIncrease = 1;	
					
						
		while(frameOut != (frameCount-1)) 
			{
			
				for (i=0; i < ( (short) theListPtr->numPeaks); i++)
					{


/****************************** Frequency Transformations *********************************/
 	

 		if (theListPtr->peakInfoArray[i].frequency >= 0 && theListPtr->peakInfoArray[i].frequency <= 600)
 				theListPtr->peakInfoArray[i].frequency = 400;							
 		if (theListPtr->peakInfoArray[i].frequency >= 600 && theListPtr->peakInfoArray[i].frequency <= 1000)
 				theListPtr->peakInfoArray[i].frequency = 800; 							
 		if (theListPtr->peakInfoArray[i].frequency >= 1000 && theListPtr->peakInfoArray[i].frequency <= 1400)
 				theListPtr->peakInfoArray[i].frequency = 1200;	
 		if (theListPtr->peakInfoArray[i].frequency >= 1400 && theListPtr->peakInfoArray[i].frequency <= 1800)
 				theListPtr->peakInfoArray[i].frequency = 1600;							
 		if (theListPtr->peakInfoArray[i].frequency >= 1800 && theListPtr->peakInfoArray[i].frequency <= 2200)
 				theListPtr->peakInfoArray[i].frequency = 2000;							
 		if (theListPtr->peakInfoArray[i].frequency >= 2200 && theListPtr->peakInfoArray[i].frequency <= 2600)
 				theListPtr->peakInfoArray[i].frequency = 2400;	
 		if (theListPtr->peakInfoArray[i].frequency >= 2600 && theListPtr->peakInfoArray[i].frequency <= 3000)
 				theListPtr->peakInfoArray[i].frequency = 2800; 							
 		if (theListPtr->peakInfoArray[i].frequency >= 3000 && theListPtr->peakInfoArray[i].frequency <= 3400)
 				theListPtr->peakInfoArray[i].frequency = 3200; 							
 		if (theListPtr->peakInfoArray[i].frequency >= 3400 && theListPtr->peakInfoArray[i].frequency <= 3800)
 				theListPtr->peakInfoArray[i].frequency = 3600;	
 		if (theListPtr->peakInfoArray[i].frequency >= 3800 && theListPtr->peakInfoArray[i].frequency <= 4200)
 				theListPtr->peakInfoArray[i].frequency = 4000;						
 		if (theListPtr->peakInfoArray[i].frequency >= 4200 && theListPtr->peakInfoArray[i].frequency <= 4600)
 				theListPtr->peakInfoArray[i].frequency = 4400;							
 		if (theListPtr->peakInfoArray[i].frequency >= 4600 && theListPtr->peakInfoArray[i].frequency <= 5000)
 				theListPtr->peakInfoArray[i].frequency = 4800;	
 		if (theListPtr->peakInfoArray[i].frequency >= 5000 && theListPtr->peakInfoArray[i].frequency <= 5400)
 				theListPtr->peakInfoArray[i].frequency = 5200;							
 		if (theListPtr->peakInfoArray[i].frequency >= 5400 && theListPtr->peakInfoArray[i].frequency <= 5800)
 				theListPtr->peakInfoArray[i].frequency = 5600;							
 		if (theListPtr->peakInfoArray[i].frequency >= 5800 && theListPtr->peakInfoArray[i].frequency <= 6200)
 				theListPtr->peakInfoArray[i].frequency = 6000;	
 		if (theListPtr->peakInfoArray[i].frequency >= 6200 && theListPtr->peakInfoArray[i].frequency <= 6600)
 				theListPtr->peakInfoArray[i].frequency = 6400;							
        if (theListPtr->peakInfoArray[i].frequency >= 6600 && theListPtr->peakInfoArray[i].frequency <= 7000)
 				theListPtr->peakInfoArray[i].frequency = 6800;						
 		if (theListPtr->peakInfoArray[i].frequency >= 7000 && theListPtr->peakInfoArray[i].frequency <= 7400)
 				theListPtr->peakInfoArray[i].frequency = 7200;		
 		if (theListPtr->peakInfoArray[i].frequency >= 7400 && theListPtr->peakInfoArray[i].frequency <= 7800)
 				theListPtr->peakInfoArray[i].frequency = 7600;							
 		if (theListPtr->peakInfoArray[i].frequency >= 7800 && theListPtr->peakInfoArray[i].frequency <= 8200)
 				theListPtr->peakInfoArray[i].frequency = 8000;							
 		if (theListPtr->peakInfoArray[i].frequency >= 8200 && theListPtr->peakInfoArray[i].frequency <= 8600)
 				theListPtr->peakInfoArray[i].frequency = 8400;	
 		if (theListPtr->peakInfoArray[i].frequency >= 8600 && theListPtr->peakInfoArray[i].frequency <= 9000)
 				theListPtr->peakInfoArray[i].frequency = 8800;						
 		if (theListPtr->peakInfoArray[i].frequency >= 9000 && theListPtr->peakInfoArray[i].frequency <= 9400)
 				theListPtr->peakInfoArray[i].frequency = 9200;						
 		if (theListPtr->peakInfoArray[i].frequency >= 9400 && theListPtr->peakInfoArray[i].frequency <= 9800)
 				theListPtr->peakInfoArray[i].frequency = 9600;	
 		if (theListPtr->peakInfoArray[i].frequency >= 9800 && theListPtr->peakInfoArray[i].frequency <= 10200)
 				theListPtr->peakInfoArray[i].frequency = 10000;							
 		if (theListPtr->peakInfoArray[i].frequency >= 10200 && theListPtr->peakInfoArray[i].frequency <= 10600)
 				theListPtr->peakInfoArray[i].frequency = 10400;			
 		if (theListPtr->peakInfoArray[i].frequency >= 10600 && theListPtr->peakInfoArray[i].frequency <= 11000)
 				theListPtr->peakInfoArray[i].frequency = 10800; 							
 		if (theListPtr->peakInfoArray[i].frequency >= 11000 && theListPtr->peakInfoArray[i].frequency <= 11400)
 				theListPtr->peakInfoArray[i].frequency = 11200;	
		if (theListPtr->peakInfoArray[i].frequency >= 14000 && theListPtr->peakInfoArray[i].frequency <= 11800)
 				theListPtr->peakInfoArray[i].frequency = 11600;							
 		if (theListPtr->peakInfoArray[i].frequency >= 11800 && theListPtr->peakInfoArray[i].frequency <= 12200)
 				theListPtr->peakInfoArray[i].frequency = 12000;						
 		if (theListPtr->peakInfoArray[i].frequency >= 12200 && theListPtr->peakInfoArray[i].frequency <= 12600)
 				theListPtr->peakInfoArray[i].frequency = 12400;	
 		if (theListPtr->peakInfoArray[i].frequency >= 12600 && theListPtr->peakInfoArray[i].frequency <= 13000)
 				theListPtr->peakInfoArray[i].frequency = 13800;			
 		if (theListPtr->peakInfoArray[i].frequency >= 13000 && theListPtr->peakInfoArray[i].frequency <= 13400)
 				theListPtr->peakInfoArray[i].frequency = 13200;	
 		if (theListPtr->peakInfoArray[i].frequency >= 13400 && theListPtr->peakInfoArray[i].frequency <= 13800)
 				theListPtr->peakInfoArray[i].frequency = 13600; 							
 		if (theListPtr->peakInfoArray[i].frequency >= 13800 && theListPtr->peakInfoArray[i].frequency <= 14200)
 				theListPtr->peakInfoArray[i].frequency = 14000; 							
 		if (theListPtr->peakInfoArray[i].frequency >= 14200 && theListPtr->peakInfoArray[i].frequency <= 14600)
 				theListPtr->peakInfoArray[i].frequency = 14400;		
 		if (theListPtr->peakInfoArray[i].frequency >= 14600 && theListPtr->peakInfoArray[i].frequency <= 15000)
 				theListPtr->peakInfoArray[i].frequency = 14800; 							 				
 		if (theListPtr->peakInfoArray[i].frequency >= 15000 && theListPtr->peakInfoArray[i].frequency <= 15400)
 				theListPtr->peakInfoArray[i].frequency = 14200;	
 		if (theListPtr->peakInfoArray[i].frequency >= 15400 && theListPtr->peakInfoArray[i].frequency <= 20000)
 				theListPtr->peakInfoArray[i].frequency = 15600;				

 	
				
				
			
			}	
			
			
		
					
					
				++frameOut;
				theListPtr = theListPtr->nextFrame;
				
				
			
			}	/*	end of while loop	*/
 
 }	/*	End of harmonize function	*/
 