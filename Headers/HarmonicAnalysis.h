/* HarmonicAnalysis.h */
/* Created 5/23/93 7:23 PM by AppMaker */

#include "Globals.h"

/*----------*/
void	OpenHarmonicAnalysis	(Str255		fName,
							 short			vRefNum,
							 short			fRefNum);
void	CloseHarmonicAnalysis	(void);
void	ControlHarmonicAnalysis	(ControlHandle	whichControl,
				 			 short	 		whichPart,
							 Point			where);
void	MouseInHarmonicAnalysis	(Point			where,
							 short			modifiers);
void	TypeInHarmonicAnalysis	(char			ch);
void	UpdateHarmonicAnalysis	(void);
void	ActivateHarmonicAnalysis	(Boolean		activate);
void	ResizeHarmonicAnalysis	(void);
pascal void ScrollHarmonicAnalysis	(short		newValue,
						 		 short		oldValue);
