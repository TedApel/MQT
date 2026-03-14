/* 	borrowed from:
 *	SoundHack .X
 *	
 *	
 */

/* All SANE calls in this file */
#include <SANE.h>

#define FLOAT	0
#define FIXED	1

double
LLog2(x)
double x;
{
	double ret;
	extended ext, extRet;
	
	x96tox80(&x, &ext);
	extRet = log2(ext);
	x80tox96(&extRet, &ret);
	return(ret);
}

double
EExp2(x)
double x;
{
	double ret;
	extended ext, extRet;
	
	x96tox80(&x, &ext);
	extRet = exp2(ext);
	x80tox96(&extRet, &ret);
	return(ret);
}

StringAppend(stringHead, stringTail, stringOut)
Str255	stringHead, stringTail, stringOut;
{
	int i;
	
	stringOut[0] = stringHead[0] + stringTail[0];
	for(i = 1; i <= stringHead[0]; i++)
		stringOut[i] = stringHead[i];
	for(i = 1; i <= stringTail[0]; i++)
		stringOut[i+stringHead[0]] = stringTail[i];
}
	
StringToFix(s,f)
Str255	s;
double	*f;
{
	extended float80;
	
	float80 = str2num(s);
	x80tox96(&float80, f);
}

FixToString(f,s)
Str255	s;
double	f;
{
	decform format;
	extended float80;
	
	format.style = FIXED;
	format.digits = 6;
	x96tox80(&f, &float80);
	num2str(&format, float80, s);
}

FixToString12(f,s)
Str255	s;
double	f;
{
	decform format;
	extended float80;
	int i, length;
	Str255	errStr;
	
	format.style = FIXED;
	format.digits = 5;
	x96tox80(&f, &float80);
	num2str(&format, float80, s);
	/*Pad String to 12 digits*/
	length = s[0];
	if(length < 11)
	{
		for(i = 0; i < length; i++)
			s[11-i] = s[length - i];
		for(;i<11; i++)
			s[11-i] = '0';
		s[0] = 11;
	}
}


ZeroFloatTable(A, n)
float A[];
long n;
{
	long i;
	
	for(i=0; i<n; i++)
		A[i] = 0.0;
}