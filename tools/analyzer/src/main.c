/*
******************************************************************
* Info
******************************************************************
* iCDBanalyzer
* 
* This tool can be used to extract and format keys, typecodes and data payload from .v files, found in SiemensEDA (former Mentor Graphics) icdb.dat databses.
* It is part of icdbDecode.
*/

/*
******************************************************************
* Includes
******************************************************************
*/
#include <stdio.h>		// Required for fprint, fopen, ...
#include <stdlib.h>		// Required for calloc to work properly
#include <stdint.h>		// Required for int32_t, uint32_t, ...
#include <string.h>		// Required for strlen
#include <time.h>		// Required for clock_t
#include "../../../icdbDecode/src/analyzer.h"	// Required for Analyzer

/*
******************************************************************
* Global Defines
******************************************************************
*/
#define _CRT_SECURE_NO_DEPRECATE			// Disable insecure function warning in VisualStudio

/*
******************************************************************
* - function name:	main()
*
* - description: 	Application entry point
*
* - parameter: 		arguments
*
* - return value: 	exit code
******************************************************************
*/
int main(int argc, char** argv)
{
	clock_t starttime = clock();
	int returnvalue = 0;
	
	// Check parameter
	if(argc < 2)
	{
		printf("No source file specified!\n");
		return -1;
	}
	else if(argc == 2) // One file
	{
		printf("Using source file %s\n", argv[1]);
	}
	else // Multiple files
	{
		printf("Using source files: %s", argv[1]);
		for( uint32_t i = 2; i < argc; i++)
		{
			printf(", %s", argv[i]);
		}
		printf("\n");
	}

	for (uint32_t i = 1; i < argc; i++)
	{
		printf("Extracting %s\n", argv[i]);
		returnvalue |= Analyzer(argv[i]);
	}
	printf("Finnish after %fs\n", (float)(clock() - starttime)/(float) CLOCKS_PER_SEC);
	return returnvalue;
}

/*
******************************************************************
* Local Functions
******************************************************************
*/
