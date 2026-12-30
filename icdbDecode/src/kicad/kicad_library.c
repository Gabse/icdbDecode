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
#include "kicad_library.h"
#include <stdio.h>							// Required for fprint, fopen, ...
#include <stdint.h>							// Required for int32_t, uint32_t, ...
#include <stdlib.h>							// Required for calloc to work properly
#include <string.h>							// Required for String compare
#include <math.h>							// Required for sqrt
#include "kicad_shared.h"					// Required for shared kicad code
#include "../common.h"						// Required for myfopen
#include "../stringutil.h"					// Required for string manipulation
#include "../cdbcmpcache/cdbcmpcache.h"	 	// Required for elements
#include "../cdbcmpcache/cmp.h"			 	// Required for cmp_struct
#include "../cdbcmpcache/pin.h"			 	// Required for pin_struct
#include "../cdbcmpcache/prop.h"   			// Required for prop_struct
#include "../cdbcatlg/cdbcatlg.h"   		// Required for cdbcatlg_struct
#include "../cdbcatlg/component.h"   		// Required for component_struct

/*
******************************************************************
* Defines
******************************************************************
*/
#define _CRT_SECURE_NO_DEPRECATE

#define PinType_ANALOG	"passive"
#define PinType_DEFAULT	"passive"
#define PinType_IN		"input"
#define PinType_OUT		"output"
#define PinType_POWER	"power_in"
#define PinType_GROUND	"input"
#define PinType_BI		"bidirectional"

/*
******************************************************************
* Local Function Prototype
******************************************************************
*/
void KiCadComponentProp(FILE*, cmp_struct);
void KiCadComponentPin(FILE*, cmp_struct);

/*
******************************************************************
* Global Variables
******************************************************************
*/


/*
******************************************************************
* Global Functions
******************************************************************
*/
/*
******************************************************************
* - function name:	StoreAsKicadLibrary()
*
* - description: 	Stores the parsed data as KiCad Library file
*
* - parameter: 		source path string; string length; file name string; file name length
*
* - return value: 	errorcode
******************************************************************
*/
int StoreAsKicadLibrary(char* path, uint32_t pathlength)
{
	uint32_t completePathLength;
	char* destination = NULL;

	// Librarys
	if(cdbcmpcache_cmp.Length == cdbcatlg_component.Length)
	{
		uint8_t* parsed = calloc(cdbcmpcache_cmp.Length, sizeof(uint8_t));
		// Clear parsed flags
		for(uint32_t i = 0; i < cdbcmpcache_cmp.Length; i++)
		{
			parsed[i] = 0;
		}
		// All Parts
		for(uint32_t i = 0; i < cdbcmpcache_cmp.Length; i++)
		{
			if(parsed[i] == 0)
			{
				destination = ((component_struct*)(cdbcatlg_component.Data))[i].Library.Text;
				completePathLength = addStrings(&destination, ((component_struct*)(cdbcatlg_component.Data))[i].Library.Text, ((component_struct*)(cdbcatlg_component.Data))[i].Library.Length, KiCadLibraryFileEnding, sizeof(KiCadLibraryFileEnding), '\0');
				// Open file
				FILE* KiCadFile = myfopen("w", path, pathlength, destination, completePathLength, DIR_SEPARATOR);
				if (KiCadFile != 0)
				{
					myPrint("\n--------------- Writing KiCad Lib file ---------------\n");
					myPrint("File: [%s]\n", destination);
				
					// File Header
					fprintf(KiCadFile, "(kicad_symbol_lib\n");
#if NewKiCad
					fprintf(KiCadFile, "\t(version 20251012)\n");
					fprintf(KiCadFile, "\t(generator \"kicad_symbol_editor\")\n");
					fprintf(KiCadFile, "\t(generator_version \"9.99\")\n");
#else
					fprintf(KiCadFile, "\t(version 20250114)\n");
					fprintf(KiCadFile, "\t(generator \"kicad_symbol_editor\")\n");
					fprintf(KiCadFile, "\t(generator_version \"9.0\")\n");
#endif
					// Lib
					for(uint32_t j = 0; j < cdbcmpcache_cmp.Length; j++)
					{
						if(strcmp(((component_struct*)(cdbcatlg_component.Data))[i].Library.Text, ((component_struct*)(cdbcatlg_component.Data))[j].Library.Text) == 0 && parsed[j] == 0)
						{
							cmp_struct cmp = ((cmp_struct*)(cdbcmpcache_cmp.Data))[j];
							component_struct component = ((component_struct*)(cdbcatlg_component.Data))[j];
							fprintf(KiCadFile, "\t(symbol \"%s\"\n", component.SymbolName.Text);
							myPrint("Component: [%s]\n", component.SymbolName.Text);

							KiCadComponentProp(KiCadFile, cmp);
							fprintf(KiCadFile, "\t\t(symbol \"%s_1_1\"\n", component.SymbolName.Text);

							// Elements
							KiCadArc(KiCadFile, cdbcmpcache_arc, component.UID, 0);
							KiCadCircle(KiCadFile, cdbcmpcache_circle, component.UID, 0);
							KiCadRectangle(KiCadFile, cdbcmpcache_rectangle, component.UID, 0);
							KiCadText(KiCadFile, cdbcmpcache_text, component.UID, 0);
							KiCadLine(KiCadFile, cdbcmpcache_line, component.UID, 0);

							KiCadComponentPin(KiCadFile, cmp);
	
							fprintf(KiCadFile, "\t\t)\n");
							fprintf(KiCadFile, "\t)\n");
							parsed[j] = 1;
						}
					}
					fprintf(KiCadFile, ")\n");
					fclose(KiCadFile);
					free(destination);
				}
				else
				{
					myPrint("Error Writing [%s] !\n", destination);
					free(destination);
					return -1;
				}
			}
		}
	}
}

/*
******************************************************************
* Local Functions
******************************************************************
*/
/*
******************************************************************
* - function name:	KiCadComponentProp()
*
* - description: 	Stores component property in KiCad
*
* - parameter: 		Pointer to KiCad file; Index of cmp struct
*
* - return value: 	-
******************************************************************
*/
void KiCadComponentProp(FILE* KiCadFile, cmp_struct cmp)
{
	// Print Property
	for(uint32_t i = 0; i < cmp.numComponentprop; i++)
	{
		// Properties starting with "$$" are not printed
		if(cmp.prop[i].Key.Text[0] == '$' && cmp.prop[i].Key.Text[1] == '$')
		{

		}
		else if(strcmp(cmp.prop[i].Key.Text, "Ref Designator") == 0)
		{
			// temporarily Clear "?"" character after refdes
			char temp = cmp.prop[i].Value.Text[cmp.prop[i].Value.Length - 1];
			cmp.prop[i].Value.Text[cmp.prop[i].Value.Length - 1] = '\0';
			fprintf(KiCadFile, "\t\t(property \"Reference\" \"%s\"\n", cmp.prop[i].Value.Text);
			cmp.prop[i].Value.Text[cmp.prop[i].Value.Length - 1] = temp;

			//KiCadTextData(KiCadFile, textdata_struct textdata);
			
			fprintf(KiCadFile, "\t\t)\n");
		}
		else
		{
			fprintf(KiCadFile, "\t\t(property \"%s\" \"%s\"\n", cmp.prop[i].Key.Text, cmp.prop[i].Value.Text);
			//(hide yes)
			fprintf(KiCadFile, "\t\t)\n");
		}
	}
}

/*
******************************************************************
* - function name:	KiCadComponentPin()
*
* - description: 	Stores component pin in KiCad
*
* - parameter: 		Pointer to KiCad file; Index of cmp struct
*
* - return value: 	-
******************************************************************
*/
void KiCadComponentPin(FILE* KiCadFile, cmp_struct cmp)
{
	char* PinType;
	for(uint32_t i = 0; i < cmp.numPin; i++)
	{
		// Get Pin type
		PinType = NULL;
		for(uint32_t j = 0; j < cmp.pin[i].numProp; j++)
		{
			if(strcmp( cmp.pin[i].prop[j].Key.Text, "Pin Type") == 0)
			{
				PinType = cmp.pin[i].prop[j].Value.Text;
				break;
			}
		}
		if (PinType == NULL)
		{
			return;
		}
		for(uint32_t j = 0; j < cmp.pin[i].numProp; j++)
		{
			if(strcmp( cmp.pin[i].prop[j].Key.Text, "Pin Number") == 0 || strcmp( cmp.pin[i].prop[j].Key.Text, "#") == 0)
			{
				// Remap pin types
				if(strcmp(PinType, "ANALOG") == 0)
				{
					fprintf(KiCadFile, "\t\t\t(pin %s line\n", PinType_ANALOG);
				}
				else if(strcmp(PinType, "IN") == 0)
				{
					fprintf(KiCadFile, "\t\t\t(pin %s line\n", PinType_IN);
				}
				else if(strcmp(PinType, "OUT") == 0)
				{
					fprintf(KiCadFile, "\t\t\t(pin %s line\n", PinType_OUT);
				}
				else if(strcmp(PinType, "POWER") == 0)
				{
					fprintf(KiCadFile, "\t\t\t(pin %s line\n", PinType_POWER);
				}
				else if(strcmp(PinType, "GROUND") == 0)
				{
					fprintf(KiCadFile, "\t\t\t(pin %s line\n", PinType_GROUND);
				}
				else if(strcmp(PinType, "BI") == 0)
				{
					fprintf(KiCadFile, "\t\t\t(pin %s line\n", PinType_BI);
				}
				else
				{
					fprintf(KiCadFile, "\t\t\t(pin %s line\n", PinType_DEFAULT);
					myPrint("Unknown pin type [%s]! \n", PinType);
				}
				int32_t xVal = cmp.pin[i].StartCoord.X - cmp.pin[i].EndCoord.X;
				int32_t yVal = cmp.pin[i].StartCoord.Y - cmp.pin[i].EndCoord.Y;
				char X[13]; // 10 char + sign + point + zero termination
				char Y[13]; // 10 char + sign + point + zero termination
				numPrint(&X[0], cmp.pin[i].EndCoord.X, CoordinateScaleX, CoordinateOffsetX);
				numPrint(&Y[0], cmp.pin[i].EndCoord.Y, CoordinateScaleY, CoordinateOffsetY);
				
				if(xVal < 0)
				{
					char Len[13]; // 10 char + sign + point + zero termination
					numPrint(&Len[0], abs(xVal), 1, 0);
					fprintf(KiCadFile, "\t\t\t\t(at %s %s 180)\n", X, Y);
					fprintf(KiCadFile, "\t\t\t\t(length %s)\n", Len);
				}
				else if(yVal > 0)
				{
					char Len[13]; // 10 char + sign + point + zero termination
					numPrint(&Len[0], yVal, 1, 0);
					fprintf(KiCadFile, "\t\t\t\t(at %s %s 90)\n", X, Y);
					fprintf(KiCadFile, "\t\t\t\t(length %s)\n", Len);
				}
				else if(yVal < 0)
				{
					char Len[13]; // 10 char + sign + point + zero termination
					numPrint(&Len[0], abs(yVal), 1, 0);
					fprintf(KiCadFile, "\t\t\t\t(at %s %s 270)\n", X, Y);
					fprintf(KiCadFile, "\t\t\t\t(length %s)\n", Len);
				}
				else
				{
					char Len[13]; // 10 char + sign + point + zero termination
					numPrint(&Len[0], xVal, 1, 0);
					fprintf(KiCadFile, "\t\t\t\t(at %s %s 0)\n", X, Y);
					fprintf(KiCadFile, "\t\t\t\t(length %s)\n", Len);
				}

				fprintf(KiCadFile, "\t\t\t\t(name \"%s\"\n", cmp.pin[i].PinName.Text);
				//	(effects
				//		(font
				//			(size 1.27 1.27)
				//		)
				//	)
				fprintf(KiCadFile, "\t\t\t\t)\n");
				fprintf(KiCadFile, "\t\t\t\t(number \"%s\"\n", cmp.pin[i].prop[j].Value.Text);
				//	(effects
				//		(font
				//			(size 1.27 1.27)
				//		)
				//	)
				fprintf(KiCadFile, "\t\t\t\t)\n");
				fprintf(KiCadFile, "\t\t\t)\n");
			}
		}
	}
}
