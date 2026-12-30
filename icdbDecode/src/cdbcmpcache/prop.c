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

/*
******************************************************************
* Includes
******************************************************************
*/
#include "prop.h"
#include <stdint.h>				// Required for int32_t, uint32_t, ...
#include <stdlib.h>				// Required for calloc to work properly
#include <stdio.h>				// Required for memcpy
#include <string.h>				// Required for memcpy
#include "../common.h"			// Required for element_struct
#include "../cdbblks/cdbblks.h"	// Required for cdbblks
#include "../common/dxdatl.h"	// Required for keys
#include "cmpatl.h"				// Required for keys

/*
******************************************************************
* Global Functions
******************************************************************
*/
/*
******************************************************************
* - function name:	ProcessProp
*
* - description: 	Processes Prop
*
* - parameter: 		element_struct pointer
*
* - return value: 	-
******************************************************************
*/
void ProcessProp(element_struct* prop)
{
	if (Cmpatl_PrpBit != NULL &&
		Cmpatl_PrpId != NULL &&
		Cmpatl_PrpStr != NULL &&
		Cmpatl_PrpAttr != NULL &&
		Cmpatl_PrpNam != NULL &&
		(*Cmpatl_PrpBit).LengthCalc == (*Cmpatl_PrpId).LengthCalc &&
		(*Cmpatl_PrpBit).LengthCalc == (*Cmpatl_PrpStr).LengthCalc &&
		(*Cmpatl_PrpAttr).LengthCalc == (*Cmpatl_PrpNam).LengthCalc &&
		prop->Length == 0
		)
	{
		prop->Length = (*Cmpatl_PrpBit).LengthCalc;
		prop->Data = calloc(prop->Length, sizeof(prop_struct));
		if (prop->Data == NULL)
		{
			myPrint("Error processing props!\n");
			return;
		}
		for (unsigned int i = 0; i < prop->Length; i++)
		{
			prop_struct* element = &(((prop_struct*)(prop->Data))[i]);

			// Value
			element->Value = CopyString(((string_struct*)(*Cmpatl_PrpStr).Data)[i]);
			
			// Value Attribute
			element->ValueAttribute = ((int*)(*Cmpatl_PrpBit).Data)[i];
			
			// Get Key
			uint16_t index = (((int*)(*Cmpatl_PrpId).Data)[i] & 0xFFF) - 1;
			if(index >= (*Cmpatl_PrpAttr).LengthCalc)
			{
				return;
			}
			
			// Key name
			element->Key = CopyString(((string_struct*)(*Cmpatl_PrpNam).Data)[index]);
			
			// Key Attribute
			element->KeyAttribute = ((int*)(*Cmpatl_PrpAttr).Data)[i];
		}
	}
	else
	{
		myPrint("Error processing props!\n");
	}
}

/*
******************************************************************
* - function name:	InitProp()
*
* - description: 	Initializes Prop
*
* - parameter: 		element_struct pointer
*
* - return value: 	-
******************************************************************
*/
void InitProp(element_struct* prop)
{
	if (prop->Length != 0 && prop->Data != NULL)
	{
		for (uint32_t i = 0; i < prop->Length; i++)
		{
			prop_struct* element = &(((prop_struct*)(prop->Data))[i]);
			if (element->Value.Text != NULL)
			{
				free(element->Value.Text);
			}

			if (element->Key.Text != NULL)
			{
				free(element->Key.Text);
			}
		}

		free(prop->Data);
		prop->Data = NULL;
		prop->Length = 0;
	}
}

/*
******************************************************************
* - function name:	GetProp()
*
* - description: 	Returns the selected prop
*
* - parameter: 		element_struct pointer, prop index
*
* - return value: 	prop struct
******************************************************************
*/
prop_struct GetProp(element_struct* prop, int idx)
{
	if (prop->Data != NULL && idx <= prop->Length && idx >= 0)
	{
		return ((prop_struct*)(prop->Data))[idx];
	}
	return (prop_struct){0};
}
