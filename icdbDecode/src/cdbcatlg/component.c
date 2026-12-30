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
#include "component.h"
#include <stdint.h>				// Required for int32_t, uint32_t, ...
#include <stdlib.h>				// Required for calloc to work properly
#include <stdio.h>				// Required for memcpy
#include <string.h>				// Required for memcpy
#include "../common.h"			// Required for element_struct
#include "catlgatl.h"			// Required for keys

/*
******************************************************************
* Global Functions
******************************************************************
*/
/*
******************************************************************
* - function name:	ProcessComponent
*
* - description: 	Processes Component
*
* - parameter: 		element_struct pointer
*
* - return value: 	-
******************************************************************
*/
void ProcessComponent(element_struct* component)
{
	if (Catlgatl_Cmp2Mvu != NULL &&
		Catlgatl_CmpCached != NULL &&
		Catlgatl_CmpDxDView != NULL &&
		Catlgatl_CmpDxDViewTime != NULL &&
		Catlgatl_CmpFlg != NULL &&
		Catlgatl_CmpNam != NULL &&
		Catlgatl_CmpPart != NULL &&
		Catlgatl_CmpTime != NULL &&
		Catlgatl_CmpUID != NULL &&
		(*Catlgatl_Cmp2Mvu).LengthCalc == (*Catlgatl_CmpCached).LengthCalc &&
		(*Catlgatl_Cmp2Mvu).LengthCalc == (*Catlgatl_CmpDxDView).LengthCalc &&
		(*Catlgatl_Cmp2Mvu).LengthCalc == (*Catlgatl_CmpDxDViewTime).LengthCalc &&
		(*Catlgatl_Cmp2Mvu).LengthCalc == (*Catlgatl_CmpFlg).LengthCalc &&
		(*Catlgatl_Cmp2Mvu).LengthCalc == (*Catlgatl_CmpNam).LengthCalc &&
		(*Catlgatl_Cmp2Mvu).LengthCalc == (*Catlgatl_CmpPart).LengthCalc &&
		(*Catlgatl_Cmp2Mvu).LengthCalc == (*Catlgatl_CmpTime).LengthCalc &&
		(*Catlgatl_Cmp2Mvu).LengthCalc == (*Catlgatl_CmpUID).LengthCalc &&
		component->Length == 0
		)
	{
		component->Length = (*Catlgatl_Cmp2Mvu).LengthCalc;
		component->Data = calloc(component->Length, sizeof(component_struct));
		if (component->Data == NULL)
		{
			return;
		}
		for (unsigned int i = 0; i < component->Length; i++)
		{
			component_struct* element = &(((component_struct*)(component->Data))[i]);

			// Mvu, IDK what this is
			element->Mvu = ((int*)(*Catlgatl_Cmp2Mvu).Data)[i];

			// Not certain what this does, propably tell if symbol is stored in database
			element->Cached = ((int*)(*Catlgatl_CmpCached).Data)[i];

			// IDK what this does
			element->DxDView = ((int*)(*Catlgatl_CmpDxDView).Data)[i];

			//LongLong ViewTime

			// IDK what this does
			element->Flag = ((int*)(*Catlgatl_CmpFlg).Data)[i];

			// Part Name
			element->SymbolName = CopyString(((string_struct*)(*Catlgatl_CmpNam).Data)[i]);

			// Lib
			element->Library = CopyString(((string_struct*)(*Catlgatl_CmpPart).Data)[i]);

			// UID
			memcpy(&element->UID, &(((char*)(*Catlgatl_CmpUID).Data)[i*8]), 8);
			
			//LongLong Time
		}
	}
	else
	{
		myPrint("Error processing components!\n");
	}
}

/*
******************************************************************
* - function name:	InitComponent()
*
* - description: 	Initializes Component
*
* - parameter: 		element_struct pointer
*
* - return value: 	-
******************************************************************
*/
void InitComponent(element_struct* component)
{
	if (component->Length != 0 && component->Data != NULL)
	{
		for (unsigned int i = 0; i < component->Length; i++)
		{
			component_struct* element = &(((component_struct*)(component->Data))[i]);
			if (element->SymbolName.Text != NULL)
			{
				free(element->SymbolName.Text);
			}
			if (element->Library.Text != NULL)
			{
				free(element->Library.Text);
			}
		}
		free(component->Data);
		component->Data = NULL;
		component->Length = 0;
	}
}

/*
******************************************************************
* - function name:	GetComponent()
*
* - description: 	Returns the selected component
*
* - parameter: 		element_struct pointer, component index
*
* - return value: 	component struct
******************************************************************
*/
component_struct GetComponent(element_struct* component, int idx)
{
	if (component->Data != NULL && idx <= component->Length && idx >= 0)
	{
		return ((component_struct*)(component->Data))[idx];
	}
	return (component_struct){0};
}
