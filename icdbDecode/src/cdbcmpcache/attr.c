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
#include "attr.h"
#include <stdint.h>		// Required for int32_t, uint32_t, ...
#include <stdlib.h>		// Required for calloc to work properly
#include <stdio.h>		// Required for memcpy
#include <string.h>		// Required for memcpy
#include "../common.h"	// Required for element_struct
#include "../common/dxdatl.h"	// Required for keys
#include "../common/textdata.h" 	// Required for textdata struct

/*
******************************************************************
* Global Functions
******************************************************************
*/
/*
******************************************************************
* - function name:	ProcessAttr()
*
* - description: 	Processes attr
*
* - parameter: 		element_struct pointer
*
* - return value: 	-
******************************************************************
*/
void ProcessAttr(element_struct* attr, element_struct* textdata)
{
	if (Dxdatl_Attr2TextData != NULL &&
		Dxdatl_AttrID != NULL &&
		Dxdatl_AttrIDDxD != NULL &&
		Dxdatl_AttrIndexDxD != NULL &&
		Dxdatl_AttrIndexDxDNet != NULL &&
		Dxdatl_AttrIndexNdx != NULL &&
		Dxdatl_AttrSegmentNum != NULL &&
		Dxdatl_AttrVisibility != NULL &&
		(*Dxdatl_Attr2TextData).LengthCalc == (*Dxdatl_AttrID).LengthCalc &&
		(*Dxdatl_Attr2TextData).LengthCalc == (*Dxdatl_AttrIndexNdx).LengthCalc &&
		(*Dxdatl_Attr2TextData).LengthCalc == (*Dxdatl_AttrSegmentNum).LengthCalc &&
		(*Dxdatl_Attr2TextData).LengthCalc == (*Dxdatl_AttrVisibility).LengthCalc &&
		attr->Length == 0
		)
	{
		attr->Length = (*Dxdatl_Attr2TextData).LengthCalc;
		attr->Data = calloc(attr->Length, sizeof(attr_struct));
		if (attr->Data == NULL)
		{
			return;
		}
		for (unsigned int i = 0; i < attr->Length; i++)
		{
			attr_struct* element = &(((attr_struct*)(attr->Data))[i]);
#if(1)
			if (
				((int_array_struct*)(*Dxdatl_AttrSegmentNum).Data)[i].Length != ((int_array_struct*)(*Dxdatl_AttrVisibility).Data)[i].Length
				)
			{
				return;
			}
			element->SublableNum = ((int_array_struct*)(*Dxdatl_AttrSegmentNum).Data)[i].Length;
			element->Sublable = calloc(element->SublableNum, sizeof(subattr_struct));
			if (element->Sublable == NULL)
			{
				return;
			}
			for (unsigned int j = 0; j < element->SublableNum; j++)
			{
				// Segment
				element->Sublable[j].SegmentNum = ((int_array_struct*)(*Dxdatl_AttrSegmentNum).Data)[i].Data[j].i32[0];
	
				// Visibility
				element->Sublable[j].Visibility = ((int_array_struct*)(*Dxdatl_AttrVisibility).Data)[i].Data[j].i32[0];
	
				// Text Formating
				element->Sublable[j].TextData = GetTextdata(textdata, ((int_array_struct*)(*Dxdatl_Attr2TextData).Data)[i].Data[j].i32[0] - 1);
			}
	
			if (Dxdatl_AttrIDDxD != NULL && attr->Length == (*Dxdatl_AttrIndexDxDNet).LengthCalc)
			{
				// IndexDXD. UID
				memcpy(&element->IndexDxDNet, &(((char*)(*Dxdatl_AttrIndexDxDNet).Data)[i * 8]), 8);
			}
	
			// IDDXD
			//element->IDDXD = ((int*)(*Dxdatl_AttrIDDxD).Data)[i];
#endif
		}
	}
	else
	{
		myPrint("Error processing attrs!\n");
	}
}

/*
******************************************************************
* - function name:	InitAttr()
*
* - description: 	Initializes attr
*
* - parameter: 		element_struct pointer
*
* - return value: 	-
******************************************************************
*/
void InitAttr(element_struct* attr)
{
	if (attr->Length != 0 && attr->Data != NULL)
	{
		for (unsigned int i = 0; i < attr->Length; i++)
		{
			free((((attr_struct*)(attr->Data))[i]).Sublable);
		}
		free(attr->Data);
		attr->Data = NULL;
		attr->Length = 0;
	}
}

/*
******************************************************************
* - function name:	GetAttr()
*
* - description: 	Returns the selected attr
*
* - parameter: 		element_struct pointer, attr index
*
* - return value: 	attr struct
******************************************************************
*/
attr_struct GetAttr(element_struct* attr, int idx)
{
	if (attr->Data != NULL && idx <= attr->Length && idx >= 0)
	{
		return ((attr_struct*)(attr->Data))[idx];
	}
	return (attr_struct){0};
}
