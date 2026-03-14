/* TrackIndex.h -- Modal dialog */
/* Created 5/23/93 7:21 PM by AppMaker */

typedef struct {
	Str255			Field4Text;
	Str255			Field6Text;
	
} TrackIndexRec, *TrackIndexRecPtr;

/*----------*/
Boolean GetTrackIndex	(TrackIndexRec		*TrackIndex);
