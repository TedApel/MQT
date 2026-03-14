/* TuningRatios.h -- Modal dialog */
/* Created 5/23/93 7:21 PM by AppMaker */

typedef struct {
	short			FindFrequenciesChoice;
	
} TuningRatiosRec, *TuningRatiosRecPtr;

/*----------*/
Boolean GetTuningRatios	(TuningRatiosRec		*TuningRatios);
