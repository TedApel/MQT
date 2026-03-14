/*
*
*
*
*									MQT
*							Copyright 1993	Ted Apel
*
*							CrossCode.c
*/

#include <math.h>
#include <stdio.h>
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

#include "ResourceDefs.h"

#include "DialogAids.h"
#include "WindowAids.h"
#include "CrossSynthesis.h"


#define ProcessButton	1 
#define CancelButton	2 
#define StaticWeightingRadio	3 
#define DynamicWeightingRadio	4 
#define AmplitudeRadio	5 
#define FrequencyRadio	6 
#define AmplitudeRadio2	7 
#define FrequencyRadio2	8 
#define Field9			9 
#define WeightingOfFileALabel	10 
#define Line11			11 
#define Field12			12 
#define WeightingOfFileALabel2	13 
#define Line14			14 

	extern		Str255	ampWeightN;
	extern		Str255	freqWeightN;
	extern		Str255	ampWeightEndN;
	extern		Str255	freqWeightEndN;
	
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

CrossSyn()
{
	
		double	tempFreqOne;
		double	tempFreqTwo;
		double	doubFreqWeight;
		double	lnTempFreqOne;
		double	lnTempFreqTwo;
		double	lnOfTwo = 0.693147181;
		double	lFrequency;
		double	lFrequencyOne;
		double	lFrequencyTwo;
		double	lnTempFreqOneA;
		double	lnTempFreqTwoB;
		
		float	frameOutFlo;
		float	frameCount3Flo;
		
		float	freqWeightStart;
		float	freqWeightEnd;
		float	ampWeightStart;
		float	ampWeightEnd;
		float	framePercent;
		
		float	freqWeight;
		float	ampWeight;
		
		float 	ampWeightNum;
		float	freqWeightNum;
		float	ampWeightEndNum;
		float	freqWeightEndNum;
		
		long	ampWeightDou;
		long	freqWeightDou;
		long	ampWeightEndDou;
		long	freqWeightEndDou;
		
		

		short				fileFormatNumber2;	
		short				headerLength2;	
		double				birthThreshold2;
		double				peakAmplitudeRange2;
		double				trackAmplitudeHysteresis2;
		double				mainLobeWidth2;
		double				sideLobeLevel2;
		double				analysisFrameLength2;
		long				originalNumSamples2;
		double				sampleRate2;
		double				frequencyDrift2;
		short				fRefNum2;

	struct peakInfo2 
	{	
	float		magnitude2;
	float 		frequency2;
	float		phase2;
	short		nextPeakIndex2;
	};
	
	struct	frameList2
	{
	short 		numPeaks2;
	struct		peakInfo2   	*peakInfoArray2;
	struct		frameList2		*nextFrame2;
	};
	
	struct frameList2	*theListHead2;
	struct	frameList2	*theListPtr2;
	struct	frameList2	*tempListPtr2;
	short 	frameCount2;
	
	short	frameCount3;
	
	short	l;

	long		curEOF2;
	long		sizeAfterHeader2;
	long		currentSize2;

	short frameOut = 0;
	short i;
	short numWritten;
	short	numPeaks3;

	double	*toWrite;
	short	*toWriteShort;
	
	SFReply			reply;

	
ProcPtr			NIL_FILE_FILTER;
int				numTypes;
SFTypeList		typeList;
SFReply			reply2;
	
	
	long 		bytecount;
	long		blockSize = 16384L;
	short		*buffPtr;
	double		*buffPtr2;
	long 		*buffPtr3;
	float		*buffPtr4;
	long		readReturn2;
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
	
	SFGetFile(myPoint, NIL_FILE_FILTER,NULL, numTypes,typeList,NULL,&reply2);

		FSOpen(reply2.fName, reply2.vRefNum, &fRefNum2);

		if(reply2.fType == 'MQAN')
		{
	
	bytecount	= 	2;	
	readReturn2 = FSRead( fRefNum2, &bytecount, buffPtr );
	fileFormatNumber2 = *buffPtr;
	
	bytecount	= 	2;	
	FSRead( fRefNum2, &bytecount, buffPtr );
	headerLength2 = *buffPtr;

	bytecount	= 	12;	
	FSRead( fRefNum2, &bytecount, buffPtr2 );
	birthThreshold2 = *buffPtr2;	
		
	bytecount	= 	12;	
	FSRead( fRefNum2, &bytecount, buffPtr2 );
	peakAmplitudeRange2 = *buffPtr2;		
	
	bytecount	= 	12;	
	FSRead( fRefNum2, &bytecount, buffPtr2 );
	trackAmplitudeHysteresis2 = *buffPtr2;	
	
	bytecount	= 	12;	
	FSRead( fRefNum2, &bytecount, buffPtr2 );
	mainLobeWidth2 = *buffPtr2;	
	
	bytecount	= 	12;	
	FSRead( fRefNum2, &bytecount, buffPtr2 );
	sideLobeLevel2 = *buffPtr2;	
	
	bytecount	= 	12;	
	FSRead( fRefNum2, &bytecount, buffPtr2 );
	analysisFrameLength2 = *buffPtr2;	
	
	bytecount	= 	4;	
	FSRead( fRefNum2, &bytecount, buffPtr3 );
	originalNumSamples2 = *buffPtr3;	
	
	bytecount	= 	12;	
	FSRead( fRefNum2, &bytecount, buffPtr2 );
	sampleRate2 = *buffPtr2;	
	
	bytecount	= 	12;	
	FSRead( fRefNum2, &bytecount, buffPtr2 );
	frequencyDrift2 = *buffPtr2;	
	}
	
	StartBusyCursor (128);
	
		
/**********************	code for reading in rest of the file *****/

frameCount2 = 0;

	theListHead2 = (struct frameList2*) NewPtr (sizeof(struct frameList2));
	
	theListHead2->peakInfoArray2=NULL;
	
	theListPtr2=theListHead2;
	
	
	GetEOF( fRefNum2, &curEOF2);		
	
	sizeAfterHeader2 = curEOF2;
	currentSize2 = curEOF2;

while(readReturn2 != eofErr)
	{
			
		bytecount = 2;
		readReturn2 = FSRead( fRefNum2, &bytecount, buffPtr);
		theListPtr2->numPeaks2 = *buffPtr;
	
		GetEOF( fRefNum2, &curEOF2);
		currentSize2 = curEOF2;
	
		theListPtr2->peakInfoArray2 = (struct peakInfo2*)
		NewPtr((theListPtr2->numPeaks2)*sizeof(struct peakInfo2));

for (i=0; i< ( (short) theListPtr2->numPeaks2); i++)
	{
	
	SpinCursor();
	
	
	bytecount = 4;
	FSRead( fRefNum2, &bytecount, buffPtr4);
	theListPtr2->peakInfoArray2[i].magnitude2 = *buffPtr4;
	
	bytecount = 4;
	FSRead( fRefNum2, &bytecount, buffPtr4);
	theListPtr2->peakInfoArray2[i].frequency2= *buffPtr4;
	
	bytecount = 4;
	FSRead( fRefNum2, &bytecount, buffPtr4);
	theListPtr2->peakInfoArray2[i].phase2= *buffPtr4;
	
	bytecount = 2;
	FSRead( fRefNum2, &bytecount, buffPtr);
	theListPtr2->peakInfoArray2[i].nextPeakIndex2= *buffPtr;
	
	}	/*	End of for loop	*/

++frameCount2;

	if(readReturn2 != eofErr) 	
		{
			tempListPtr2 = (struct frameList2*) NewPtr(sizeof(struct frameList2));
			theListPtr2->nextFrame2 = tempListPtr2;
			theListPtr2 = tempListPtr2;
			
		}		/*	End of if loop	*/

			else	
				theListPtr2->nextFrame2=NULL;
	
}	/*	End of while loop	*/
	
	
	StopBusyCursor();
	
	
/*-----------------------------------------------------------*/

/*		Set Weights for Amplitude and Frequency				*/
		

	StringToNum(ampWeightN, &ampWeightDou);
	StringToNum(freqWeightN, &freqWeightDou);
	StringToNum(ampWeightEndN, &ampWeightEndDou);
	StringToNum(freqWeightEndN, &freqWeightEndDou);
	
	ampWeightNum = (long) ampWeightDou;
	freqWeightNum = (long) freqWeightDou;
	ampWeightEndNum = (long) ampWeightEndDou;
	freqWeightEndNum = (long) freqWeightEndDou;
	
	ampWeightStart =    ( (ampWeightNum)*.01);
	freqWeightStart =   ( (freqWeightNum)*.01);
	ampWeightEnd =      ( (ampWeightEndNum)*.01);
	freqWeightEnd =     ( (freqWeightEndNum)*.01);
		
/*------------------------------------------------------------*/

/****************************	Write New File	******************************/
	theListPtr = theListHead;
	theListPtr2 = theListHead2;
	
	
	
	/*	determine while frame has more peaks	*/
	
	if (frameCount <= frameCount2)
		{
		frameCount3 = frameCount;
		}
		else
		{
		frameCount3 = frameCount2;
		}
		
		
	StartBusyCursor(128);
	
		while(frameOut != (frameCount3-1)) 	/*	while not at the end	*/
			{
			
			frameOutFlo = (float)frameOut;
			frameCount3Flo = (float)frameCount3;
			
				framePercent = (frameOutFlo/frameCount3Flo);
				
						if(framePercent >= 1){ framePercent = 1;}
						
		ampWeight = ((ampWeightStart)*(1-framePercent)) + ((ampWeightEnd)*(framePercent));
		freqWeight = ((freqWeightStart)*(1-framePercent)) + ((freqWeightEnd)*(framePercent));
				
					if ( (theListPtr->numPeaks) >= (theListPtr2->numPeaks2) )
						{ numPeaks3 = (theListPtr2->numPeaks2); }
							else
						{ numPeaks3 = (theListPtr->numPeaks);}
				
				for (i=0; i < ( (short) numPeaks3); i++) 
					{
					
					SpinCursor();
					
			((*((*theListPtr).peakInfoArray+i)).magnitude)	 = 
				( (ampWeight)*((*((*theListPtr).peakInfoArray+i)).magnitude) +
						(1-ampWeight)*((*((*theListPtr2).peakInfoArray2+i)).magnitude2));
						
					
								/* error Correction	*/
								if( ((*((*theListPtr).peakInfoArray+i)).magnitude) >
																1 || 
									((*((*theListPtr).peakInfoArray+i)).frequency) < 0 )
									{
						((*((*theListPtr).peakInfoArray+i)).magnitude)	 = 
								((*((*theListPtr).peakInfoArray+i)).magnitude);
									}
									/*	End of error Correction	*/
								
/*------------------Frequency Cross Synthesis---------------------------------*/					
						
						
	doubFreqWeight = (double) freqWeight;
										
	tempFreqOne = (double) ((*((*theListPtr).peakInfoArray+i)).frequency);
	tempFreqTwo = (double) ((*((*theListPtr2).peakInfoArray2+i)).frequency2);
	
	lnTempFreqOneA = log(tempFreqOne);
	lnTempFreqTwoB = log(tempFreqTwo);	
				
	lnTempFreqOne = (lnTempFreqOneA/lnOfTwo);
	lnTempFreqTwo = (lnTempFreqTwoB/lnOfTwo);
	
	lFrequencyOne = (1-doubFreqWeight) * (lnTempFreqOne);
	lFrequencyTwo = (doubFreqWeight) * (lnTempFreqTwo);
	
	lFrequency = lFrequencyOne + lFrequencyTwo;
			
	((*((*theListPtr).peakInfoArray+i)).frequency)	 = (float) (pow(2,lFrequency));
				
					
/*------------------------------------------------------------------------------*/		
						
								/* error Correction	*/
								
								if( ((*((*theListPtr).peakInfoArray+i)).frequency) >
																20000 || 
									((*((*theListPtr).peakInfoArray+i)).frequency) < 0 )
									{
						((*((*theListPtr).peakInfoArray+i)).frequency)	 = 
								((*((*theListPtr).peakInfoArray+i)).frequency);
									}
									/*	End of error Correction	*/
						
					}		/*	End of if Loop	*/
						
				++frameOut;
				theListPtr = theListPtr->nextFrame;
				theListPtr2 = theListPtr2->nextFrame2;
				
				StopBusyCursor();
				
				
			}	/*	End of While Loop	*/

}		/*		End or Cross Syn Code	*/

