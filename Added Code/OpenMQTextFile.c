

/*
*
*
*
*					MQT
*			Copyright 1993  Ted Apel	
*
*			OPEN AND READ MQ TEXT FILES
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

	extern	short				fileFormatNumber;	
	extern	short				headerLength;	
	extern	double				birthThreshold;
	extern	double				peakAmplitudeRange;
	extern	double				trackAmplitudeHysteresis;
	extern	double				mainLobeWidth;
	extern	double				sideLobeLevel;
	extern	double				analysisFrameLength;
	extern	long				originalNumSamples;
	extern	double				sampleRate;
	extern	double				frequencyDrift;
	extern	short				fRefNum;
	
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
	
	extern	short 	frameCount;
	
	
void 	OpenMQTextfile ()
{

Str255	textFileFormatNumber;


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
	
	long	longfileFormatNumber;		/*	changed from long	*/
	long	longheaderLength;
	
	
	
	long 		bytecount;
	long		blockSize = 16384L;
	short		*buffPtr;		
	double		*buffPtr2;
	long 		*buffPtr3;
	float		*buffPtr4;
	Str255		*buffPtr5;
	char		*buffPtr6;
	
	
	long		readReturn;
	Point		myPoint;
		
	buffPtr = (short *)NewPtr(blockSize * sizeof(short));	
	buffPtr2= (double *)NewPtr(blockSize * sizeof(double));
	buffPtr3= (long *)NewPtr(blockSize * sizeof(long));
	buffPtr4= (float *)NewPtr(blockSize * sizeof(float));
	buffPtr5= (Str255 *)NewPtr(blockSize * sizeof(Str255));
	buffPtr6= (char *)NewPtr(blockSize * sizeof(char));
	
	
	typeList[0] = 'TEXT';
	typeList[1] = 'TEXT';
	myPoint.h = 0x0040;
	myPoint.v = 0x0040;
	numTypes = 2;
	
	SFGetFile(myPoint, NIL_FILE_FILTER,NULL, numTypes,typeList,NULL,&reply);

		FSOpen(reply.fName, reply.vRefNum, &fRefNum);
		
		StartBusyCursor(128);

		if(reply.fType == 'TEXT')
		{
	
	
	/* read in text for conversion to binary MQ file	*/
	
	bytecount= 5;
	FSRead( fRefNum, &bytecount, buffPtr5);
	StringToNum(*buffPtr5, &longfileFormatNumber);
	fileFormatNumber = (short) longfileFormatNumber;
	
		bytecount = 0;
		FSRead (fRefNum, &bytecount, buffPtr5);
	
	bytecount	= 	6;	
	FSRead( fRefNum, &bytecount, buffPtr5 );
	StringToNum(*buffPtr5, &longheaderLength);	
	headerLength = (short) longheaderLength;
	
		bytecount = 1;
		FSRead (fRefNum, &bytecount, buffPtr5);
			
	bytecount	= 	12;	
	FSRead( fRefNum, &bytecount, buffPtr5 );
	StringToFix(*buffPtr5, &birthThreshold);
	
	bytecount	= 	12;	
	FSRead( fRefNum, &bytecount, buffPtr5 );
	StringToFix(*buffPtr5, &peakAmplitudeRange);	
	
	bytecount	= 	12;	
	FSRead( fRefNum, &bytecount, buffPtr5 );
	StringToFix(*buffPtr5, &trackAmplitudeHysteresis);
	
	
/*		things go wrong		*/

	
	bytecount	= 	12;	
	FSRead( fRefNum, &bytecount, buffPtr5 );
	StringToFix(*buffPtr5, &mainLobeWidth);

	

	
	
	bytecount	= 	12;	
	FSRead( fRefNum, &bytecount, buffPtr5 );
	StringToFix(*buffPtr5, &sideLobeLevel);
	
	

	
	bytecount	= 	12;	
	FSRead( fRefNum, &bytecount, buffPtr5 );
	StringToFix(*buffPtr5, &analysisFrameLength);

	

	
	bytecount	= 	4;	
	FSRead( fRefNum, &bytecount, buffPtr5 );
	StringToNum(*buffPtr5, &originalNumSamples);

		


	
	bytecount	= 	12;	
	FSRead( fRefNum, &bytecount, buffPtr5 );
	StringToFix(*buffPtr5, &sampleRate);
	
	

	
	bytecount	= 	12;	
	FSRead( fRefNum, &bytecount, buffPtr5 );
	StringToFix(*buffPtr5, &frequencyDrift);


	
	
	
	}
	
	
	
	
/**********************	code for reading in rest of the file *****/


/*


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
	
	
	
	
	
	
/*	
	
	
	
	
}	/*	End of while loop	*/
	
	
	StopBusyCursor ();
	
	
GetMQFileInfo();



}	/*				END OF OpenMQFile				*/

