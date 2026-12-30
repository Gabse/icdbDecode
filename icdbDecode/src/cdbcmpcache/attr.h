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
#ifndef _ATTR_H
#define _ATTR_H

/*
******************************************************************
* Global Includes
******************************************************************
*/
#include <stdint.h>					// Required for int32_t, uint32_t, ...
#include "../common.h"				// Required for element_struct
#include "../uid.h"					// Required for uid_union
#include "../common/textdata.h"  	// Required for textdata struct

/*
******************************************************************
* Structures
******************************************************************
*/
typedef struct subattr_struct
{
	textdata_struct TextData;
	int SegmentNum;
	visibility_type Visibility;
} subattr_struct;

typedef struct attr_struct
{
	int IDDXD;
	subattr_struct* Sublable;
	int SublableNum;
	uid_union IndexDxDNet;
} attr_struct;

/*
******************************************************************
* Global Functions
******************************************************************
*/
extern void ProcessAttr(element_struct*, element_struct*);
extern void InitAttr(element_struct*);
extern attr_struct GetAttr(element_struct*, int);

#endif //_ATTR_H
