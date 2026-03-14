
#include <stdio.h>
#include <ctype.h>
#include "midifile.h"

/* These lines are needed to use the library */
FILE *fp;
myputc(c) { return(putc(c,fp));}


 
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

	double	ourAnalysisFrameLength;
	
			int	note;	/*	changed from short	*/
		int	velocity;	/*	changed from short	*/
		
	float	toMidiFrequency;	
	double	toMidiVelocity;		/*	changed from float	*/
	
	unsigned long	startTime;
	unsigned long	endTime;
	unsigned long	duration;
	unsigned long	beatsPerSecond;

	short frameOut = 0;
	short i;
	short numWritten;

	

	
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


midiOut()
	
	{


	Point			myPoint;
	SFReply			reply;
	long 			bytecount;
	
	myPoint.h = 0x0040;
	myPoint.v = 0x0040;
	
	
	/*	
	SFPutFile (myPoint, "\pSave Current MIDI Text File as:", "\p", NULL, &reply);
	Create(reply.fName,reply.vRefNum, 'ttxt', 'TEXT');
	FSOpen(reply.fName, reply.vRefNum, &fRefNum);

	*/

maMidi();

	
}	/*		End of midiOut	*/
	
	
	

	
int mywritetrack(track)
int track;  
{
    int i;
    unsigned char data[2];
 	double	fToTwelve;
    double	dFrequency;
    double	divLgFToTwelve;
    double	lgFToTwelve;
    
    	ourAnalysisFrameLength = analysisFrameLength*1000;
   		mf_write_tempo((unsigned long)500000); /* 120 beats/per/second *
		theListPtr = theListHead;
									
	while(frameOut != (frameCount-1)) 
		{
			beatsPerSecond = beatsPerSecond + ((long) analysisFrameLength*1000);
			
		for (i=0; ((i <= 16)&&(i <( (short) theListPtr->numPeaks) )); i++)
			{
				
				dFrequency = (double) ((*((*theListPtr).peakInfoArray+i)).frequency);
		
				fToTwelve = pow( dFrequency, 12);
				lgFToTwelve = log (fToTwelve);
				divLgFToTwelve = (lgFToTwelve/0.693);
				note = (int) (divLgFToTwelve - 36.38);
				
				velocity = (int) ( ((*((*theListPtr).peakInfoArray+i)).magnitude)*127 );				
				
    			data[0] = note; 		
     			data[1] = velocity; 		
     	
       			startTime = 0;
      	 		endTime =  (unsigned long) ourAnalysisFrameLength;
       
       			if(!mf_write_midi_event(startTime,note_on,0,data,2l)) return(-1);
       			if(!mf_write_midi_event(endTime,note_off,0,data,2l)) return(-1);
  
    		}	
    		
				
			++frameOut;
			theListPtr = theListPtr->nextFrame;
		
		}
		
    return(1);
} /* end of write_track() */



maMidi()

{
    if((fp = fopen("MIDIfile","w")) == 0L)
	printf("f1to0: unable to open file MIDIfile for writing.\n");

    Mf_putc = myputc;
    Mf_writetrack = mywritetrack;

    /* write a single track */
    mfwrite(1,1,480,fp);
}

