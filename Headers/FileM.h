/* FileM.h */
/* Created 5/23/93 7:24 PM by AppMaker */

/*----------*/
void	InitFileM	(void);
Boolean	OkToOpen	(OSType		fType);
void	OpenDoc		(Str255		fileName,
				 	 short		vRefNum);
void	OpenApp		(void);
void	DoClose		(void);
void	DoQuit		(void);
void	DoFile		(short		itemNr);
