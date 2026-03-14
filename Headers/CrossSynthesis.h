/* CrossSynthesis.h -- Modal dialog */
/* Created 5/23/93 7:21 PM by AppMaker */

typedef struct {
	Str255			Field3Text;
	Str255			Field9Text;
	Str255			Field12Text;
	Str255			Field13Text;
	
} CrossSynthesisRec, *CrossSynthesisRecPtr;

/*----------*/
Boolean GetCrossSynthesis	(CrossSynthesisRec		*CrossSynthesis);
