/*
******************************************************************
* Info
******************************************************************
* iCDBdecode
*
* This tool can be used to analyze and decompress Siemens EDA (former Mentor Graphics) icdb.dat files.
* It's intend is to gain understanding of the file format, in order to allow interoperability with other EDA packages.
*
* The tool is based on initial research done by Patrick Yeon (https://github.com/patrickyeon/icdb2fs) in 2011.
* The research was performed by analyzing various icdb.dat files (basically staring at the hex editor for hours),
* No static or dynamic code analysis of any proprietary executable files was used to gain information about the file format.
*
* This project uses the Zlib library (https://www.zlib.net/) for decompression.
*/
#ifndef _CMP_H
#define _CMP_H

/*
******************************************************************
* Global Includes
******************************************************************
*/
#include <stdint.h>				// Required for int32_t, uint32_t, ...
#include "../common.h"			// Required for element_struct
#include "prop.h"		// Required for prop_struct
#include "pin.h"				// Required for pin_struct

/*
******************************************************************
* Enums
******************************************************************
*/

/*
******************************************************************
* Structures
******************************************************************
*/
typedef struct cmp_struct
{
	uint32_t numPin;
	pin_struct* pin;
	uint32_t numComponentprop;
	prop_struct* prop;
} cmp_struct;

/*
******************************************************************
* Global Functions
******************************************************************
*/
extern void ProcessCmp(element_struct*, element_struct*, element_struct*);
extern void InitCmp(element_struct*);
extern cmp_struct GetCmp(element_struct*, int);

#endif //_CMP_H
