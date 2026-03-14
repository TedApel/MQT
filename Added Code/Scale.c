/*
*
*
*
*
*											MQT
*
*								Copyright	1993	Ted Apel
*
*							Analyze MQ file for Scale Content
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
#include "GlobalsMQ.c"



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
extern		short 				frameCount;

extern	struct peakInfo 
	{	
	double		magnitude;
	double 		frequency;
	double		phase;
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
	

Scale()

	{
	


	short j,n;
	short	total;
	short	orig;
	short	base;
	short	temp;
	
	short ar, br, cr, dr;
	
	short	analysisFrame;

	double  a;
	double	b;
	

	double	testAmp=0;
	double numPeaksAnalysis;
	
	short 	frameOut = 0;
	short 	i;
	long 	bytecount;
	
	double	magArray[40];
	double	freqArray[40];
	double	ratioArray[40];
	short  numArray[40];
	short	denomArray[40];
	double	fundamental;
	
	/*	Pick Mid frame in MQ file	*/
	
	
	analysisFrame = frameCount/2;	
	
	
	
	/*			Make Arrays		*/
	
	
	
	theListPtr = theListHead;
	
		while(frameOut = analysisFrame) 
			{
	
			numPeaksAnalysis = ((*theListPtr).numPeaks);
			
				for (i=0; i < ( (short) theListPtr->numPeaks); i++)
					{
			
							
					magArray[i]	= 	((*((*theListPtr).peakInfoArray+i)).magnitude);
	
					freqArray[i] =	((*((*theListPtr).peakInfoArray+i)).frequency);
					
		
					}		
					
				++frameOut;
				theListPtr = theListPtr->nextFrame;
				
		
				}
			
		
	/*	Order list from Low to High	*/
	
for (j = 2 ; j <=n; j++)
	{
	a = magArray[j];
	b = freqArray[j];
	
	i = j-1;
	while (i > 0 && magArray[i] > a)
		{
		magArray[i+1]	=	magArray[i];
		freqArray[i+1]	= 	freqArray[i];
		
		i--;
		}
		
	magArray[i+1] = a;
	freqArray[i+1]= b;
	
	}
	
	
	/*	Assign Fundamental	*/
	
	fundamental = freqArray[40];
	
	
	
	/*	Octive Reduce	*/
	
	for (i=0; i=40; i++)
		{
		if (freqArray[i] > (fundamental*2)	&& freqArray[i] < (fundamental*4)	)
			{freqArray[i] = freqArray[i]/2;};
		
		if (freqArray[i] > (fundamental*4)	&& freqArray[i] < (fundamental*8)	)
			{freqArray[i] = freqArray[i]/4;};	
			
		if (freqArray[i] > (fundamental*8)	&& freqArray[i] < (fundamental*16)	)
			{freqArray[i] = freqArray[i]/8;};	
			
		if (freqArray[i] > (fundamental*16)	&& freqArray[i] < (fundamental*32)	)
			{freqArray[i] = freqArray[i]/16;};		
			
		if (freqArray[i] > (fundamental*32)	&& freqArray[i] < (fundamental*64)	)
			{freqArray[i] = freqArray[i]/32;};
			
		if (freqArray[i] > (fundamental*64)	&& freqArray[i] < (fundamental*128)	)
			{freqArray[i] = freqArray[i]/64;};	
			
		if (freqArray[i] > (fundamental*128)	&& freqArray[i] < (fundamental*256)	)
			{freqArray[i] = freqArray[i]/128;};	
			
		if (freqArray[i] > (fundamental*256)	&& freqArray[i] < (fundamental*512)	)
			{freqArray[i] = freqArray[i]/256;};	
		}
	
	
	
		
	/*		Check if Unique	*/
	
		for (i=0; i=40; i++)
		
			if (freqArray[i] = freqArray[i+1])
				{
					freqArray[i] = 0;
				}
				
	
	
	/*	Make new array for Doing Ratio stuff	*/
	
	
	for (i = 0 ; i = 40; i++)
		{
		
		ratioArray[i] = freqArray[i];
		
		}
		
				
	/*		Convert To ratio	*/
	 	for (i = 0 ; i = 40; i++)
	 	
	 	{
	 	
	 	ratioArray[i] = (ratioArray[i]/fundamental);
	 	
	 	
		}
	
	/*		Reduce ratio		*/
	
	
	for (i = 0 ; i = 40; i++)
	
	{
	
	orig = ar = (ratioArray[i] * base) + .5;
	br 	= base;
	
	if (ar > br)
		{
		temp = ar;
		ar = br;
		br = temp;
		}
	
	while(ar > 0)
		{
		cr = (br / ar);
		dr = br - ar * cr;
		br = ar;
		ar = dr;
		}
	
	numArray[i] = orig / br;
	denomArray[i] = base / br;
	
	}
	
	
	
	
	/*		Write to screen	*/
	
	
	
	
	}	/*			End of Scale Code	*/
	
	