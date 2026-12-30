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
#include "pin.h"
#include <stdint.h>				// Required for int32_t, uint32_t, ...
#include <stdlib.h>				// Required for calloc to work properly
#include <stdio.h>				// Required for memcpy
#include <string.h>				// Required for memcpy
#include "../common.h"			// Required for element_struct
#include "../common/dxdatl.h"	// Required for keys
#include "cmpatl.h"				// Required for keys
#include "prop.h"				// Required for prop

/*
******************************************************************
* Global Functions
******************************************************************
*/
/*
******************************************************************
* - function name:	ProcessPin()
*
* - description: 	Processes pin
*
* - parameter: 		element_struct pointer
*
* - return value: 	-
******************************************************************
*/
void ProcessPin(element_struct* pin, element_struct* property, element_struct* label, element_struct* prop)
{
	if (Dxdatl_Pin2Style != NULL &&
		Dxdatl_Pin2Label != NULL &&
		Dxdatl_PinEnd != NULL &&
		Dxdatl_PinID != NULL &&
		Dxdatl_PinInverted != NULL &&
		Dxdatl_PinSide != NULL &&
		Dxdatl_PinStart != NULL &&
		Cmpatl_Pin2Prps != NULL &&
		Cmpatl_PinNam != NULL &&
		Cmpatl_PinTyp != NULL &&
		Cmpatl_PinUID != NULL &&
		//(*Dxdatl_Pin2Style).LengthCalc == (*Dxdatl_Pin2Label).LengthCalc &&
		(*Dxdatl_Pin2Style).LengthCalc == (*Dxdatl_PinEnd).LengthCalc &&
		(*Dxdatl_Pin2Style).LengthCalc == (*Dxdatl_PinID).LengthCalc &&
		(*Dxdatl_Pin2Style).LengthCalc == (*Dxdatl_PinStart).LengthCalc &&
		(*Dxdatl_Pin2Style).LengthCalc == (*Dxdatl_PinInverted).LengthCalc &&
		(*Dxdatl_Pin2Style).LengthCalc == (*Dxdatl_PinSide).LengthCalc &&
		(*Dxdatl_Pin2Style).LengthCalc == (*Cmpatl_Pin2Prps).LengthCalc &&
		(*Dxdatl_Pin2Style).LengthCalc == (*Cmpatl_PinNam).LengthCalc &&
		(*Dxdatl_Pin2Style).LengthCalc == (*Cmpatl_PinTyp).LengthCalc &&
		(*Dxdatl_Pin2Style).LengthCalc == (*Cmpatl_PinUID).LengthCalc &&
		pin->Length == 0
		)
	{
		pin->Length = (*Dxdatl_Pin2Style).LengthCalc;
		pin->Data = calloc(pin->Length, sizeof(pin_struct));
		if (pin->Data == NULL)
		{
			return;
		}
		for (unsigned int i = 0; i < pin->Length; i++)
		{
			pin_struct* element = &(((pin_struct*)(pin->Data))[i]);

			// Property
			element->Property = GetProperty(property, ((int*)(*Dxdatl_Pin2Style).Data)[i] - 1);
		
			// Start/End point
			element->EndCoord = ((coordinate_struct*)(*Dxdatl_PinEnd).Data)[i];
			element->StartCoord = ((coordinate_struct*)(*Dxdatl_PinStart).Data)[i];
			
			// Label
			element->Label = GetLabel(label, ((int*)(*Dxdatl_Pin2Label).Data)[i] - 1);
			
			// Invert
			element->Invert = ((invert_type*)(*Dxdatl_PinInverted).Data)[i];
			
			// Side
			element->Side = ((side_type*)(*Dxdatl_PinSide).Data)[i];
		
			// ID
			element->ID = ((int*)(*Dxdatl_PinID).Data)[i];
			
			// Property
			element->numProp = ((int_array_struct*)(*Cmpatl_Pin2Prps).Data)[i].Length;
			
			((pin_struct*)(pin->Data))[i].prop = calloc(((pin_struct*)(pin->Data))[i].numProp, sizeof(prop_struct));
			if (((pin_struct*)(pin->Data))[i].prop == NULL)
			{
				return;
			}
			int32_t idx_acc = -1;
			
			for (uint32_t j = 0; j < ((pin_struct*)(pin->Data))[i].numProp; j++)
			{
				uint32_t idx = (((int_array_struct*)(*Cmpatl_Pin2Prps).Data)[i].Data)[j].i32[0];
				idx_acc += idx + 1;
				
				// Simple safety
				if (idx_acc > prop->Length)
				{
					myPrint("Error processing prop!\n");
					return;
				}
				((pin_struct*)(pin->Data))[i].prop[j] = GetProp(prop, idx_acc - 1);
			}

			// Pin name
			element->PinName = CopyString(((string_struct*)(*Cmpatl_PinNam).Data)[i]);

			// PinTyp
			element->PinType = ((int*)(*Cmpatl_PinTyp).Data)[i];
			
			// UID
			memcpy(&element->UID, &(((char*)(*Cmpatl_PinUID).Data)[i * 8]), 8);
		}
	}
	else
	{
		myPrint("Error processing pins!\n");
	}
}

/*
******************************************************************
* - function name:	InitPin()
*
* - description: 	Initializes pin
*
* - parameter: 		element_struct pointer
*
* - return value: 	-
******************************************************************
*/
void InitPin(element_struct* pin)
{
	if (pin->Length != 0 && ((pin_struct*)(pin->Data)) != NULL)
	{
		for (uint32_t i = 0; i < pin->Length; i++)
		{
			pin_struct* element = &(((pin_struct*)(pin->Data))[i]);
			if (element->PinName.Text != NULL)
			{
				free(element->PinName.Text);
			}
			if (element->prop != NULL)
			{
				free(element->prop);
			}
		}
		free(pin->Data);
		pin->Data = NULL;
		pin->Length = 0;
	}
}

/*
******************************************************************
* - function name:	GetPin()
*
* - description: 	Returns the selected pin
*
* - parameter: 		element_struct pointer, pin index
*
* - return value: 	pin struct
******************************************************************
*/
pin_struct GetPin(element_struct* pin, int idx)
{
	if (pin->Data != NULL && idx <= pin->Length && idx >= 0)
	{
		return ((pin_struct*)(pin->Data))[idx];
	}
	return (pin_struct){ 0 };
}
