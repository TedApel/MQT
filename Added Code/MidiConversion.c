/*
*
*
*						MQT
*					CopyRight	1993	Ted Apel
*
*					MIDI FILE CONVERSION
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


extern	int note;
extern	int	velocity;


frequencyToMidiNote(double	textFreq)

	{
	
	

	/*
	if (textFreq >= ?????? && textFreq <= ??????) {note = 20;	return(note);}
	if (textFreq >= ?????? && textFreq <= ??????) {note = 21;	return(note);}
	*/
	
	if (textFreq >= 00.000 && textFreq <= 27.500) {note = 22;	return(note);}
	if (textFreq >= 27.500 && textFreq <= 29.135) {note = 23;	return(note);}
	if (textFreq >= 29.135 && textFreq <= 30.868) {note = 24;	return(note);}
	if (textFreq >= 30.868 && textFreq <= 32.703) {note = 25;	return(note);}
	if (textFreq >= 32.703 && textFreq <= 34.648) {note = 26;	return(note);}
	if (textFreq >= 34.648 && textFreq <= 36.708) {note = 27;	return(note);}
	if (textFreq >= 36.708 && textFreq <= 38.891) {note = 28;	return(note);}
	if (textFreq >= 38.891 && textFreq <= 41.203) {note = 29;	return(note);}
	if (textFreq >= 41.203 && textFreq <= 43.654) {note = 30;	return(note);}
	if (textFreq >= 43.654 && textFreq <= 46.249) {note = 31;	return(note);}
	if (textFreq >= 46.249 && textFreq <= 48.999) {note = 32;	return(note);}
	if (textFreq >= 48.999 && textFreq <= 51.913) {note = 33;	return(note);}
	if (textFreq >= 51.913 && textFreq <= 55.000) {note = 34;	return(note);}
	if (textFreq >= 55.000 && textFreq <= 58.270) {note = 35;	return(note);}
	if (textFreq >= 58.270 && textFreq <= 61.735) {note = 36;	return(note);}
	if (textFreq >= 61.735 && textFreq <= 65.406) {note = 37;	return(note);}
	if (textFreq >= 65.406 && textFreq <= 69.296) {note = 38;	return(note);}
	if (textFreq >= 69.296 && textFreq <= 73.416) {note = 39;	return(note);}
	if (textFreq >= 73.416 && textFreq <= 77.782) {note = 40;	return(note);}
	if (textFreq >= 77.782 && textFreq <= 82.407) {note = 41;	return(note);}
	if (textFreq >= 82.407 && textFreq <= 87.307) {note = 42;	return(note);}
	if (textFreq >= 87.307 && textFreq <= 92.499) {note = 43;	return(note);}
	if (textFreq >= 92.499 && textFreq <= 97.999) {note = 44;	return(note);}
	if (textFreq >= 97.999 && textFreq <= 103.83) {note = 45;	return(note);}
	if (textFreq >= 103.83 && textFreq <= 110.00) {note = 46;	return(note);}
	if (textFreq >= 110.00 && textFreq <= 116.54) {note = 47;	return(note);}
	if (textFreq >= 116.54 && textFreq <= 123.47) {note = 48;	return(note);}
	if (textFreq >= 123.47 && textFreq <= 130.81) {note = 49;	return(note);}
	if (textFreq >= 130.81 && textFreq <= 146.83) {note = 50;	return(note);}
	if (textFreq >= 138.59 && textFreq <= 146.83) {note = 51;	return(note);}
	if (textFreq >= 146.83 && textFreq <= 155.56) {note = 52;	return(note);}
	if (textFreq >= 155.56 && textFreq <= 164.81) {note = 53;	return(note);}
	if (textFreq >= 164.81 && textFreq <= 174.61) {note = 54;	return(note);}
	if (textFreq >= 174.61 && textFreq <= 185.00) {note = 55;	return(note);}
	if (textFreq >= 185.00 && textFreq <= 196.00) {note = 56;	return(note);}
	if (textFreq >= 196.00 && textFreq <= 207.65) {note = 57;	return(note);}
	if (textFreq >= 207.65 && textFreq <= 220.00) {note = 58;	return(note);}
	if (textFreq >= 220.00 && textFreq <= 233.08) {note = 59;	return(note);}
	if (textFreq >= 233.08 && textFreq <= 246.94) {note = 60;	return(note);}
	if (textFreq >= 246.94 && textFreq <= 261.63) {note = 60;	return(note);}
	if (textFreq >= 261.63 && textFreq <= 277.18) {note = 60;	return(note);}
	if (textFreq >= 277.18 && textFreq <= 293.66) {note = 61;	return(note);}
 	if (textFreq >= 293.66 && textFreq <= 311.13) {note = 62;	return(note);}
 	if (textFreq >= 311.13 && textFreq <= 329.63) {note = 63;	return(note);}
 	if (textFreq >= 329.63 && textFreq <= 349.23) {note = 64;	return(note);}
 	if (textFreq >= 349.23 && textFreq <= 369.99) {note = 65;	return(note);}
 	if (textFreq >= 369.99 && textFreq <= 392.00) {note = 66;	return(note);}
 	if (textFreq >= 392.00 && textFreq <= 415.30) {note = 67;	return(note);}
 	if (textFreq >= 415.30 && textFreq <= 440.00) {note = 68;	return(note);}
 	if (textFreq >= 440.00 && textFreq <= 466.16) {note = 69;	return(note);}
 	if (textFreq >= 466.16 && textFreq <= 493.88) {note = 70;	return(note);}
 	if (textFreq >= 493.88 && textFreq <= 523.25) {note = 71;	return(note);}
 	if (textFreq >= 523.25 && textFreq <= 554.37) {note = 72;	return(note);}
 	if (textFreq >= 554.37 && textFreq <= 587.33) {note = 73;	return(note);}
 	if (textFreq >= 587.33 && textFreq <= 622.25) {note = 74;	return(note);}
 	if (textFreq >= 622.25 && textFreq <= 629.26) {note = 75;	return(note);}
 	if (textFreq >= 659.26 && textFreq <= 698.46) {note = 76;	return(note);}
 	if (textFreq >= 698.46 && textFreq <= 739.99) {note = 77;	return(note);}
 	if (textFreq >= 739.99 && textFreq <= 783.99) {note = 78;	return(note);}
 	if (textFreq >= 783.99 && textFreq <= 830.61) {note = 79;	return(note);}
 	if (textFreq >= 830.61 && textFreq <= 880.00) {note = 80;	return(note);}
 	if (textFreq >= 880.00 && textFreq <= 923.33) {note = 81;	return(note);}
 	if (textFreq >= 923.33 && textFreq <= 987.77) {note = 82;	return(note);}
 	if (textFreq >= 987.77 && textFreq <= 1046.5) {note = 83;	return(note);}
 	if (textFreq >= 1046.5 && textFreq <= 1108.7) {note = 84;	return(note);}
 	if (textFreq >= 1108.7 && textFreq <= 1174.7) {note = 85;	return(note);}
 	if (textFreq >= 1174.7 && textFreq <= 1244.5) {note = 86;	return(note);}
 	if (textFreq >= 1244.5 && textFreq <= 1318.5) {note = 87;	return(note);}
 	if (textFreq >= 1318.5 && textFreq <= 1396.9) {note = 88;	return(note);}
 	if (textFreq >= 1396.9 && textFreq <= 1480.0) {note = 89;	return(note);}
 	if (textFreq >= 1480.0 && textFreq <= 1568.0) {note = 90;	return(note);}
 	if (textFreq >= 1568.0 && textFreq <= 1661.2) {note = 91;	return(note);}
 	if (textFreq >= 1661.2 && textFreq <= 1760.0) {note = 92;	return(note);}
 	if (textFreq >= 1760.0 && textFreq <= 1864.7) {note = 93;	return(note);}
 	if (textFreq >= 1864.7 && textFreq <= 1975.5) {note = 94;	return(note);}
 	if (textFreq >= 1975.5 && textFreq <= 2093.0) {note = 95;	return(note);}
 	if (textFreq >= 2093.0 && textFreq <= 2217.5) {note = 96;	return(note);}
 	if (textFreq >= 2217.5 && textFreq <= 2349.3) {note = 97;	return(note);}
 	if (textFreq >= 2349.3 && textFreq <= 2489.0) {note = 98;	return(note);}
 	if (textFreq >= 2489.0 && textFreq <= 2637.0) {note = 99;	return(note);}
 	if (textFreq >= 2637.0 && textFreq <= 2793.8) {note = 100;return(note);}
 	if (textFreq >= 2793.8 && textFreq <= 2960.0) {note = 101;return(note);}
 	if (textFreq >= 2960.0 && textFreq <= 3136.0) {note = 102;return(note);}
 	if (textFreq >= 3136.0 && textFreq <= 3322.4) {note = 103;return(note);}
 	if (textFreq >= 3322.4 && textFreq <= 3520.0) {note = 104;return(note);}
 	if (textFreq >= 3520.0 && textFreq <= 3729.3) {note = 105;return(note);}
 	if (textFreq >= 3729.3 && textFreq <= 3951.1) {note = 106;return(note);}
 	if (textFreq >= 3951.1 && textFreq <= 4186.0) {note = 107;return(note);}
 	if (textFreq >= 4186.0 && textFreq <= 20000.0) {note = 108;return(note);}
 
		
	}	/*	End of frequencyToMidiNote	*/
	

magnitudeToMidiVelocity(double	textMag)

	{

	textMag = textMag*.01;
	


	if (textMag < 0.000000)	{	velocity = 0;	return(velocity);	}
	
if (textMag >= 0.000000 && textMag <= 0.008) {velocity = 1; return(velocity);}
if (textMag >= 0.008 && textMag <= 0.016) {velocity = 2; return(velocity);}
if (textMag >= 0.016 && textMag <= 0.024) {velocity = 3; return(velocity);}
if (textMag >= 0.024 && textMag <= 0.031) {velocity = 4; return(velocity);}
if (textMag >= 0.031 && textMag <= 0.039) {velocity = 5; return(velocity);}
if (textMag >= 0.039 && textMag <= 0.047) {velocity = 6; return(velocity);}
if (textMag >= 0.047 && textMag <= 0.055) {velocity = 7; return(velocity);}
if (textMag >= 0.055 && textMag <= 0.063) {velocity = 8; return(velocity);}
if (textMag >= 0.063 && textMag <= (9/127)) {velocity = 9; return(velocity);}
if (textMag >= (9/127) && textMag <= (10/127)) {velocity = 10; return(velocity);}
if (textMag >= (10/127) && textMag <= (11/127)) {velocity = 11; return(velocity);}
if (textMag >= (11/127) && textMag <= (12/127)) {velocity = 12; return(velocity);}
if (textMag >= (12/127) && textMag <= (13/127)) {velocity = 13; return(velocity);}
if (textMag >= (13/127) && textMag <= (14/127)) {velocity = 14; return(velocity);}
if (textMag >= (14/127) && textMag <= (15/127)) {velocity = 15; return(velocity);}
if (textMag >= (15/127) && textMag <= (16/127)) {velocity = 16; return(velocity);}
if (textMag >= (16/127) && textMag <= (17/127)) {velocity = 17; return(velocity);}
if (textMag >= (17/127) && textMag <= (18/127)) {velocity = 18; return(velocity);}
if (textMag >= (18/127) && textMag <= (19/127)) {velocity = 19; return(velocity);}
if (textMag >= (19/127) && textMag <= (20/127)) {velocity = 20; return(velocity);}
if (textMag >= (20/127) && textMag <= (21/127)) {velocity = 21; return(velocity);}
if (textMag >= (21/127) && textMag <= (22/127)) {velocity = 22; return(velocity);}
if (textMag >= (22/127) && textMag <= (23/127)) {velocity = 23; return(velocity);}
if (textMag >= (23/127) && textMag <= (24/127)) {velocity = 24; return(velocity);}
if (textMag >= (24/127) && textMag <= (25/127)) {velocity = 25; return(velocity);}
if (textMag >= (25/127) && textMag <= (26/127)) {velocity = 26; return(velocity);}
if (textMag >= (26/127) && textMag <= (27/127)) {velocity = 27; return(velocity);}
if (textMag >= (27/127) && textMag <= (28/127)) {velocity = 28; return(velocity);}
if (textMag >= (28/127) && textMag <= (29/127)) {velocity = 29; return(velocity);}
if (textMag >= (29/127) && textMag <= (30/127)) {velocity = 30; return(velocity);}
if (textMag >= (30/127) && textMag <= (31/127)) {velocity = 31; return(velocity);}
if (textMag >= (31/127) && textMag <= (32/127)) {velocity = 32; return(velocity);}
if (textMag >= (32/127) && textMag <= (33/127)) {velocity = 33; return(velocity);}
if (textMag >= (33/127) && textMag <= (34/127)) {velocity = 34; return(velocity);}
if (textMag >= (34/127) && textMag <= (35/127)) {velocity = 35; return(velocity);}
if (textMag >= (35/127) && textMag <= (36/127)) {velocity = 36; return(velocity);}
if (textMag >= (36/127) && textMag <= (37/127)) {velocity = 37; return(velocity);}
if (textMag >= (37/127) && textMag <= (38/127)) {velocity = 38; return(velocity);}
if (textMag >= (38/127) && textMag <= (39/127)) {velocity = 39; return(velocity);}
if (textMag >= (39/127) && textMag <= (40/127)) {velocity = 40; return(velocity);}
if (textMag >= (40/127) && textMag <= (41/127)) {velocity = 41; return(velocity);}
if (textMag >= (41/127) && textMag <= (42/127)) {velocity = 42; return(velocity);}
if (textMag >= (42/127) && textMag <= (43/127)) {velocity = 43; return(velocity);}
if (textMag >= (43/127) && textMag <= (47/127)) {velocity = 44; return(velocity);}
if (textMag >= (44/127) && textMag <= (45/127)) {velocity = 45; return(velocity);}
if (textMag >= (45/127) && textMag <= (46/127)) {velocity = 46; return(velocity);}
if (textMag >= (46/127) && textMag <= (47/127)) {velocity = 47; return(velocity);}
if (textMag >= (47/127) && textMag <= (48/127)) {velocity = 48; return(velocity);}
if (textMag >= (48/127) && textMag <= (49/127)) {velocity = 49; return(velocity);}
if (textMag >= (49/127) && textMag <= (50/127)) {velocity = 50; return(velocity);}
if (textMag >= (50/127) && textMag <= (51/127)) {velocity = 51; return(velocity);}
if (textMag >= (51/127) && textMag <= (52/127)) {velocity = 52; return(velocity);}
if (textMag >= (52/127) && textMag <= (53/127)) {velocity = 53; return(velocity);}
if (textMag >= (53/127) && textMag <= (54/127)) {velocity = 54; return(velocity);}
if (textMag >= (54/127) && textMag <= (55/127)) {velocity = 55; return(velocity);}
if (textMag >= (55/127) && textMag <= (56/127)) {velocity = 56; return(velocity);}
if (textMag >= (56/127) && textMag <= (57/127)) {velocity = 57; return(velocity);}
if (textMag >= (57/127) && textMag <= (58/127)) {velocity = 58; return(velocity);}
if (textMag >= (58/127) && textMag <= (59/127)) {velocity = 59; return(velocity);}
if (textMag >= (59/127) && textMag <= (60/127)) {velocity = 60; return(velocity);}
if (textMag >= (60/127) && textMag <= (61/127)) {velocity = 61; return(velocity);}
if (textMag >= (61/127) && textMag <= (62/127)) {velocity = 62; return(velocity);}
if (textMag >= (62/127) && textMag <= (63/127)) {velocity = 63; return(velocity);}
if (textMag >= (63/127) && textMag <= (64/127)) {velocity = 64; return(velocity);}
if (textMag >= (64/127) && textMag <= (65/127)) {velocity = 65; return(velocity);}
if (textMag >= (65/127) && textMag <= (66/127)) {velocity = 66; return(velocity);}
if (textMag >= (66/127) && textMag <= (67/127)) {velocity = 67; return(velocity);}
if (textMag >= (67/127) && textMag <= (68/127)) {velocity = 68; return(velocity);}
if (textMag >= (68/127) && textMag <= (69/127)) {velocity = 69; return(velocity);}
if (textMag >= (69/127) && textMag <= (70/127)) {velocity = 70; return(velocity);}
if (textMag >= (70/127) && textMag <= (71/127)) {velocity = 71; return(velocity);}
if (textMag >= (71/127) && textMag <= (72/127)) {velocity = 72; return(velocity);}
if (textMag >= (72/127) && textMag <= (73/127)) {velocity = 73; return(velocity);}
if (textMag >= (73/127) && textMag <= (74/127)) {velocity = 74; return(velocity);}
if (textMag >= (74/127) && textMag <= (75/127)) {velocity = 75; return(velocity);}
if (textMag >= (75/127) && textMag <= (76/127)) {velocity = 76; return(velocity);}
if (textMag >= (76/127) && textMag <= (77/127)) {velocity = 77; return(velocity);}
if (textMag >= (77/127) && textMag <= (78/127)) {velocity = 78; return(velocity);}
if (textMag >= (78/127) && textMag <= (79/127)) {velocity = 79; return(velocity);}
if (textMag >= (79/127) && textMag <= (80/127)) {velocity = 80; return(velocity);}
if (textMag >= (80/127) && textMag <= (81/127)) {velocity = 81; return(velocity);}
if (textMag >= (81/127) && textMag <= (82/127)) {velocity = 82; return(velocity);}
if (textMag >= (82/127) && textMag <= (83/127)) {velocity = 83; return(velocity);}
if (textMag >= (83/127) && textMag <= (84/127)) {velocity = 84; return(velocity);}
if (textMag >= (84/127) && textMag <= (85/127)) {velocity = 85; return(velocity);}
if (textMag >= (85/127) && textMag <= (86/127)) {velocity = 86; return(velocity);}
if (textMag >= (86/127) && textMag <= (87/127)) {velocity = 87; return(velocity);}
if (textMag >= (87/127) && textMag <= (88/127)) {velocity = 88; return(velocity);}
if (textMag >= (88/127) && textMag <= (89/127)) {velocity = 89; return(velocity);}
if (textMag >= (89/127) && textMag <= (90/127)) {velocity = 90; return(velocity);}
if (textMag >= (90/127) && textMag <= (91/127)) {velocity = 91; return(velocity);}
if (textMag >= (91/127) && textMag <= (92/127)) {velocity = 92; return(velocity);}
if (textMag >= (92/127) && textMag <= (93/127)) {velocity = 93; return(velocity);}
if (textMag >= (93/127) && textMag <= (94/127)) {velocity = 94; return(velocity);}
if (textMag >= (94/127) && textMag <= (95/127)) {velocity = 95; return(velocity);}
if (textMag >= (95/127) && textMag <= (96/127)) {velocity = 96; return(velocity);}
if (textMag >= (96/127) && textMag <= (97/127)) {velocity = 97; return(velocity);}
if (textMag >= (97/127) && textMag <= (98/127)) {velocity = 98; return(velocity);}
if (textMag >= (98/127) && textMag <= (99/127)) {velocity = 99; return(velocity);}
if (textMag >= (99/127) && textMag <= (100/127)) {velocity = 100; return(velocity);}
if (textMag >= (100/127) && textMag <= (101/127)) {velocity = 101; return(velocity);}
if (textMag >= (101/127) && textMag <= (102/127)) {velocity = 102; return(velocity);}
if (textMag >= (102/127) && textMag <= (103/127)) {velocity = 103; return(velocity);}
if (textMag >= (103/127) && textMag <= (104/127)) {velocity = 104; return(velocity);}
if (textMag >= (104/127) && textMag <= (105/127)) {velocity = 105; return(velocity);}
if (textMag >= (105/127) && textMag <= (106/127)) {velocity = 106; return(velocity);}
if (textMag >= (106/127) && textMag <= (107/127)) {velocity = 107; return(velocity);}
if (textMag >= (107/127) && textMag <= (108/127)) {velocity = 108; return(velocity);}
if (textMag >= (108/127) && textMag <= (109/127)) {velocity = 109; return(velocity);}
if (textMag >= (109/127) && textMag <= (110/127)) {velocity = 110; return(velocity);}
if (textMag >= (110/127) && textMag <= (111/127)) {velocity = 111; return(velocity);}
if (textMag >= (111/127) && textMag <= (112/127)) {velocity = 112; return(velocity);}
if (textMag >= (112/127) && textMag <= (113/127)) {velocity = 113; return(velocity);}
if (textMag >= (113/127) && textMag <= (114/127)) {velocity = 114; return(velocity);}
if (textMag >= (114/127) && textMag <= (115/127)) {velocity = 115; return(velocity);}
if (textMag >= (115/127) && textMag <= (116/127)) {velocity = 116; return(velocity);}
if (textMag >= (116/127) && textMag <= (117/127)) {velocity = 117; return(velocity);}
if (textMag >= (117/127) && textMag <= (118/127)) {velocity = 118; return(velocity);}
if (textMag >= (118/127) && textMag <= (119/127)) {velocity = 119; return(velocity);}
if (textMag >= (119/127) && textMag <= (120/127)) {velocity = 120; return(velocity);}
if (textMag >= (120/127) && textMag <= (121/127)) {velocity = 121; return(velocity);}
if (textMag >= (121/127) && textMag <= (122/127)) {velocity = 123; return(velocity);}
if (textMag >= (122/127) && textMag <= (123/127)) {velocity = 124; return(velocity);}
if (textMag >= (123/127) && textMag <= (124/127)) {velocity = 125; return(velocity);}
if (textMag >= (124/127) && textMag <= (125/127)) {velocity = 126; return(velocity);}
if (textMag >= (125/127) && textMag <= (127/127)) {velocity = 127; return(velocity);}


	if (textMag > 1.000000) { velocity = 47; return(velocity);	}
	
	}	/*	End of magnitude to midi velocity	*/
	