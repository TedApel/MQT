/* ResourceDefs.h */
/* Created 5/23/93 7:25 PM by AppMaker */

/* ALRT IDs */
#define AboutID			1 
#define WrongTypeID		2 
#define IOErrorID		4 
#define SaveID			5 
#define RevertID		6 
#define CantOverwriteID	7 
#define CantPrintID		8 
#define FinishedCrossSynthesisID	139 
#define FinishedReharmonizingID	140 
#define FinishedRandomizingID	141 
#define FinishedNormalizeID	142 
#define FinishedTrackIndexID	143 

/* DLOG IDs */
#define MakeSpectraFileID	128 
#define CrossSynthesisID	130 
#define HarmonizeID		131 
#define NormalizeID		132 
#define RandomizeID		133 
#define TrackIndexID	134 
#define AboutStartupID	135 
#define TuningRatiosID	136 
#define MQFileInfoID	137 
#define ScaleInfoID		138 

/* ICN# IDs */
#define ApplID			128 
#define DocID			129 

/* MBAR IDs */
#define MainMenuID		1 
#define HierMenusID		2 

/* MENU IDs */
#define AppleID			1 
#define AppleAboutMQT				1 

#define FileID			2 
#define FileOpenMQFile				1 
#define FileOpenMQTextFile			2 
#define FileClose					4 
#define FileQuit					7 

#define EditID			3 
#define EditUndo					1 
#define EditCut						3 
#define EditCopy					4 
#define EditPaste					5 
#define EditClear					6 
#define EditSelectAll				7 
#define EditShowClipboard			9 

#define AnalysisID		4 
#define AnalysisFindHarmonicRatios	1 

#define TransformID		5 
#define TransformCrossSynthesis		1 
#define TransformReharmonize		2 
#define TransformNormalizePhase		3 
#define TransformLengthen			4 
#define TransformChangeTrackIndex	5 

#define SaveMQFileAsID	6 
#define SaveMQFileAsLemurFile		1 
#define SaveMQFileAsTextFile		2 
#define SaveMQFileAsMIDIFile		3 
#define SaveMQFileAsCsoundFile		4 
#define SaveMQFileAsx3DGraphFile	5 


/* STR  IDs */
#define SaveAsPromptID	202 

/* WIND IDs */
#define MainWindowID	1 
#define HarmonicAnalysisID	2 


/*menu handles*/
extern MenuHandle		AppleMenu;
extern MenuHandle		FileMenu;
extern MenuHandle		EditMenu;
extern MenuHandle		AnalysisMenu;
extern MenuHandle		TransformMenu;
extern MenuHandle		SaveMQFileAsMenu;
