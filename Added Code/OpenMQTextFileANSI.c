
/*
*
*
*
*					MQT
*			Copyright 1993  Ted Apel	
*
*			OPEN AND READ MQ TEXT FILES using ANSI
*
*
*/

#include <stdio.h>
#include <ctype.h>
#include "midifile.h"

FILE *MQFILE;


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
	
	
	
void	FlushFile( FILE *MQFILE )
{
	int c;
	
	while (( (c= fgetc( MQFILE )) != '\n') && (c != EOF ) ) 
		;
}




	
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
	
	int	testInt;
	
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


			if(reply.good == FALSE)
			return;
			
			
	p2cstr(reply.fName);
	
	
	MQFILE = fopen((char *)reply.fName,"r");

		StartBusyCursor(128);
	
	fscanf(MQFILE, "%hd", &fileFormatNumber);
	fscanf(MQFILE, "%hd", &headerLength);
	fscanf(MQFILE, "%Lf", &birthThreshold);

	fscanf(MQFILE, "%Lf", &peakAmplitudeRange);

	fscanf(MQFILE, "%Lf", &trackAmplitudeHysteresis);
	fscanf(MQFILE, "%Lf", &mainLobeWidth);
	fscanf(MQFILE, "%Lf", &sideLobeLevel);
	fscanf(MQFILE, "%Lf", &analysisFrameLength);
	fscanf(MQFILE, "%ld",&originalNumSamples);
	fscanf(MQFILE, "%Lf", &sampleRate);
	fscanf(MQFILE, "%Lf", &frequencyDrift);

	
	frameCount = 0;
	theListHead = (struct frameList*) NewPtr (sizeof(struct frameList));
	theListHead->peakInfoArray=NULL;
	theListPtr=theListHead;



while(readReturn != EOF)
	{
			
		readReturn = fscanf(MQFILE, "%d\n", &(theListPtr->numPeaks));
	
			

		theListPtr->peakInfoArray = (struct peakInfo*)
		NewPtr((theListPtr->numPeaks)*sizeof(struct peakInfo));

for (i=0; i< ( (short) theListPtr->numPeaks); i++)
	{
	
		SpinCursor();


	fscanf(MQFILE, "%f\n", &((*((*theListPtr).peakInfoArray+i)).magnitude));

	fscanf(MQFILE, "%f\n", &((*((*theListPtr).peakInfoArray+i)).frequency));

	fscanf(MQFILE, "%f\n", &((*((*theListPtr).peakInfoArray+i)).phase));

	fscanf(MQFILE, "%d\n", &((*((*theListPtr).peakInfoArray+i)).nextPeakIndex));

	
	
	

	}	

++frameCount;

	if(readReturn != EOF) 	
		{
			tempListPtr = (struct frameList*) NewPtr(sizeof(struct frameList));
			theListPtr->nextFrame = tempListPtr;
			theListPtr = tempListPtr;
			
		}		

			else	
			{
				theListPtr->nextFrame=NULL;
			}

}	
	
	
	StopBusyCursor ();

	
	
GetMQFileInfo();



}	
