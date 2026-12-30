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
#include "cmp.h"
#include <stdint.h>				// Required for int32_t, uint32_t, ...
#include <stdlib.h>				// Required for calloc to work properly
#include <stdio.h>				// Required for memcpy
#include <string.h>				// Required for memcpy
#include "../common.h"			// Required for element_struct
#include "../common/dxdatl.h"	// Required for keys
#include "cmpatl.h"				// Required for keys

/*
******************************************************************
* Global Functions
******************************************************************
*/
/*
******************************************************************
* - function name:	ProcessCmp()
*
* - description: 	Processes cmp
*
* - parameter: 		element_struct pointer
*
* - return value: 	-
******************************************************************
*/
void ProcessCmp(element_struct* cmp, element_struct* pin, element_struct* prop)
{
	if (Cmpatl_CmpPins != NULL &&
		Cmpatl_CmpPrps != NULL &&
//		(*Cmpatl_CmpPins).LengthCalc == (*Cmpatl_CmpPrps).LengthCalc &&
		cmp->Length == 0
		)
	{
		cmp->Length = (*Cmpatl_CmpPins).LengthCalc;
		cmp->Data = calloc(cmp->Length, sizeof(cmp_struct));
		if (cmp->Data == NULL)
		{
			return;
		}
		for (uint32_t i = 0; i < cmp->Length; i++)
		{
			cmp_struct* element = &(((cmp_struct*)(cmp->Data))[i]);
			// Pin
			element->numPin = ((int_array_struct*)(*Cmpatl_CmpPins).Data)[i].Length;
			element->pin = calloc(element->numPin, sizeof(pin_struct));
			if (element->pin == NULL)
			{
				return;
			}
			int32_t idx_acc = -1;

			for (uint32_t j = 0; j < element->numPin; j++)
			{
				uint32_t idx = (((int_array_struct*)(*Cmpatl_CmpPins).Data)[i].Data)[j].i32[0];
				idx_acc += idx + 1;
				
				// Simple safety
				if (idx_acc > pin->Length)
				{
					myPrint("Error processing pin!\n");
					return;
				}
				
				element->pin[j] = GetPin(pin, idx_acc - 1);
			}
			// Component Properties
			element->numComponentprop = ((int_array_struct*)(*Cmpatl_CmpPrps).Data)[i].Length;
			element->prop = calloc(element->numComponentprop, sizeof(prop_struct));
			if (element->prop == NULL)
			{
				return;
			}
			idx_acc = -1;

			for (uint32_t j = 0; j < element->numComponentprop; j++)
			{
				uint32_t idx = (((int_array_struct*)(*Cmpatl_CmpPrps).Data)[i].Data)[j].i32[0];
				idx_acc += idx + 1;
				
				// Simple safety
				if (idx_acc > prop->Length)
				{
					myPrint("Error processing prop!\n");
					return;
				}
				element->prop[j] = GetProp(prop, idx_acc - 1);
			}
		}
	}
	else
	{
		myPrint("Error processing cmps!\n");
	}
}

/*
******************************************************************
* - function name:	InitCmp()
*
* - description: 	Initializes cmp
*
* - parameter: 		element_struct pointer
*
* - return value: 	-
******************************************************************
*/
void InitCmp(element_struct* cmp)
{
	if (cmp->Length != 0 && ((cmp_struct*)(cmp->Data)) != NULL)
	{
		for (uint32_t i = 0; i < cmp->Length; i++)
		{
			cmp_struct* element = &(((cmp_struct*)(cmp->Data))[i]);
			if (element->pin != NULL)
			{
				free(element->pin);
			}
			if (element->prop != NULL)
			{
				free(element->prop);
			}
		}
		free(cmp->Data);
		cmp->Data = NULL;
		cmp->Length = 0;
	}
}

/*
******************************************************************
* - function name:	GetCmp()
*
* - description: 	Returns the selected cmp
*
* - parameter: 		element_struct pointer, cmp index
*
* - return value: 	cmp struct
******************************************************************
*/
cmp_struct GetCmp(element_struct* cmp, int32_t idx)
{
	if (cmp->Data != NULL && idx <= cmp->Length && idx >= 0)
	{
		return ((cmp_struct*)(cmp->Data))[idx];
	}
	return (cmp_struct){ 0 };
}
