/* MainWindow.h */
/* Created 5/23/93 7:23 PM by AppMaker */

#include "Globals.h"

/*----------*/
void	OpenMainWindow		(Str255		fName,
							 short			vRefNum,
							 short			fRefNum);
void	CloseMainWindow		(void);
void	ControlMainWindow	(ControlHandle	whichControl,
				 			 short	 		whichPart,
							 Point			where);
void	MouseInMainWindow	(Point			where,
							 short			modifiers);
void	TypeInMainWindow	(char			ch);
void	UpdateMainWindow	(void);
void	ActivateMainWindow	(Boolean		activate);
void	ResizeMainWindow	(void);
pascal void ScrollMainWindow	(short		newValue,
						 		 short		oldValue);
