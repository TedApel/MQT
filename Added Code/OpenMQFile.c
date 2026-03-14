

/*
*
*
*
*					MQT
*			Copyright 1993  Ted Apel	
*
*			OPEN AND READ MQ FILES
*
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




		short				fileFormatNumber;	
		short				headerLength;	
		double				birthThreshold;
		double				peakAmplitudeRange;
		double				trackAmplitudeHysteresis;
		double				mainLobeWidth;
		double				sideLobeLevel;
		double				analysisFrameLength;
		long				originalNumSamples;
		double				sampleRate;
		double				frequencyDrift;
		short				fRefNum;


	struct peakInfo 
	{	
	float		magnitude;
	float 		frequency;
	float		phase;
	short		nextPeakIndex;
	};
	
	struct	frameList
	{
	short 		numPeaks;
	struct		peakInfo   		*peakInfoArray;
	struct		frameList		*nextFrame;
	};
	
	struct frameList	*theListHead;
	

	struct	frameList	*theListPtr;
	struct	frameList	*tempListPtr;
	
	short 	frameCount;
	
	
void 	OpenMQfile ()
{


	/********	declarations for reading in rest of file	*****/
	
	
	short	i,j;


	long		curEOF;
	long		sizeAfterHeader;
	long		currentSize;
	
	/************************************************************/
	
	
	
	
ProcPtr			NIL_FILE_FILTER;
int				numTypes;
SFTypeList		typeList;
SFReply			reply;
	
	
	
	
	long 		bytecount;
	long		blockSize = 16384L;
	short		*buffPtr;
	double		*buffPtr2;
	long 		*buffPtr3;
	float		*buffPtr4;
	long		readReturn;
	Point		myPoint;
		
	buffPtr = (short *)NewPtr(blockSize * sizeof(short));	
	buffPtr2= (double *)NewPtr(blockSize * sizeof(double));
	buffPtr3= (long *)NewPtr(blockSize * sizeof(long));
	buffPtr4= (float *)NewPtr(blockSize * sizeof(float));
	
	typeList[0] = 'MQAN';
	typeList[1] = 'MQHF';
	myPoint.h = 0x0040;
	myPoint.v = 0x0040;
	numTypes = 2;
	
	SFGetFile(myPoint, NIL_FILE_FILTER,NULL, numTypes,typeList,NULL,&reply);
		if(reply.good == FALSE)
			return;
			
			
		FSOpen(reply.fName, reply.vRefNum, &fRefNum);
		
				
				
		StartBusyCursor(128);

		
			
		if(reply.fType == 'MQAN')
		{
	
	bytecount	= 	2;	
	readReturn = FSRead( fRefNum, &bytecount, buffPtr );
	fileFormatNumber = *buffPtr;
	
	bytecount	= 	2;	
	FSRead( fRefNum, &bytecount, buffPtr );
	headerLength = *buffPtr;

	bytecount	= 	12;	
	FSRead( fRefNum, &bytecount, buffPtr2 );
	birthThreshold = *buffPtr2;	
		
	bytecount	= 	12;	
	FSRead( fRefNum, &bytecount, buffPtr2 );
	peakAmplitudeRange = *buffPtr2;		
	
	bytecount	= 	12;	
	FSRead( fRefNum, &bytecount, buffPtr2 );
	trackAmplitudeHysteresis = *buffPtr2;	
	
	bytecount	= 	12;	
	FSRead( fRefNum, &bytecount, buffPtr2 );
	mainLobeWidth = *buffPtr2;	
	
	bytecount	= 	12;	
	FSRead( fRefNum, &bytecount, buffPtr2 );
	sideLobeLevel = *buffPtr2;	
	
	bytecount	= 	12;	
	FSRead( fRefNum, &bytecount, buffPtr2 );
	analysisFrameLength = *buffPtr2;	
	
	bytecount	= 	4;	
	FSRead( fRefNum, &bytecount, buffPtr3 );
	originalNumSamples = *buffPtr3;	
	
	bytecount	= 	12;	
	FSRead( fRefNum, &bytecount, buffPtr2 );
	sampleRate = *buffPtr2;	
	
	bytecount	= 	12;	
	FSRead( fRefNum, &bytecount, buffPtr2 );
	frequencyDrift = *buffPtr2;	
	}
	
	
/**********************	code for reading in rest of the file *****/


frameCount = 0;

	theListHead = (struct frameList*) NewPtr (sizeof(struct frameList));
	
	theListHead->peakInfoArray=NULL;
	
	theListPtr=theListHead;
		
	
	GetEOF( fRefNum, &curEOF);		
	
	sizeAfterHeader = curEOF;
	currentSize = curEOF;

while(readReturn != eofErr)
	{
			
		
			
		bytecount = 2;
		readReturn = FSRead( fRefNum, &bytecount, buffPtr);
		theListPtr->numPeaks = *buffPtr;
	
		GetEOF( fRefNum, &curEOF);
		currentSize = curEOF;
	
		theListPtr->peakInfoArray = (struct peakInfo*)
		NewPtr((theListPtr->numPeaks)*sizeof(struct peakInfo));

for (i=0; i< ( (short) theListPtr->numPeaks); i++)
	{
	
		SpinCursor();
		
		
	bytecount = 4;
	FSRead( fRefNum, &bytecount, buffPtr4);
	theListPtr->peakInfoArray[i].magnitude = *buffPtr4;
	
	bytecount = 4;
	FSRead( fRefNum, &bytecount, buffPtr4);
	theListPtr->peakInfoArray[i].frequency= *buffPtr4;
	
	bytecount = 4;
	FSRead( fRefNum, &bytecount, buffPtr4);
	theListPtr->peakInfoArray[i].phase= *buffPtr4;
	
	bytecount = 2;
	FSRead( fRefNum, &bytecount, buffPtr);
	theListPtr->peakInfoArray[i].nextPeakIndex= *buffPtr;
	
	}	/*	End of for loop	*/

++frameCount;

	if(readReturn != eofErr) 	
		{
			tempListPtr = (struct frameList*) NewPtr(sizeof(struct frameList));
			theListPtr->nextFrame = tempListPtr;
			theListPtr = tempListPtr;
			
		}		/*	End of if loop	*/

			else	
				theListPtr->nextFrame=NULL;
	
}	/*	End of while loop	*/
	
	
	StopBusyCursor ();
	
	
GetMQFileInfo();



}	/*				END OF OpenMQFile				*/

