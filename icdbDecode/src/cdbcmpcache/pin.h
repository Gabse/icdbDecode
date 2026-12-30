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
#ifndef _PIN_H
#define _PIN_H

/*
******************************************************************
* Global Includes
******************************************************************
*/
#include <stdint.h>				// Required for int32_t, uint32_t, ...
#include "../common.h"			// Required for element_struct
#include "../common/label.h"	// Required for label_struct
#include "prop.h"				// Required for prop

/*
******************************************************************
* Enums
******************************************************************
*/
#if C23
typedef enum invert_type : uint8_t
{
#else
typedef enum invert_type
{
#endif
	invert_normal		= 0,	//ToDo
	invert_inverse		= 1,	//ToDo
	invert_default		= 255,  //ToDo
}invert_type;

#if C23
typedef enum side_type : uint8_t
{
#else
typedef enum side_type
{
#endif
	side_normal			= 0,	// ToDo
	side_inverse		= 1,	// ToDo
	side_default		= 255,  // ToDo
}side_type;

/*
******************************************************************
* Structures
******************************************************************
*/
typedef struct pin_struct
{
	coordinate_struct StartCoord;
	coordinate_struct EndCoord;
	property_struct Property;
	label_struct Label;
	invert_type Invert;
	side_type Side;
	int ID;
	string_struct PinName;
	int PinType;
	uid_union UID;
	uint32_t numProp;
	prop_struct* prop;
} pin_struct;

/*
******************************************************************
* Global Functions
******************************************************************
*/
extern void ProcessPin(element_struct*, element_struct*, element_struct*, element_struct*);
extern void InitPin(element_struct*);
extern pin_struct GetPin(element_struct*, int);

#endif //_PIN_H
