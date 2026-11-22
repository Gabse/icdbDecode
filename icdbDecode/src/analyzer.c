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
#include "common.h"		// Required for parseFile
#include "stringutil.h"	// Required for string manipulation
#include "uid.h"		// Required for uid_union

/*
******************************************************************
* Function Prototypes
******************************************************************
*/
void AnalyzerWrite(FILE*, char*, unsigned int);

/*
******************************************************************
* Global Variables
******************************************************************
*/
FILE* KeyCsvFile = NULL;
FILE* Txtfile = NULL;
char* name = NULL;
char* nameSmall = NULL;
unsigned int nameLen = 0;
char* FilePath = NULL;
unsigned int FilePathLen = 0;
char* DataPath = NULL;
unsigned int DataPathLen = 0;

/*
******************************************************************
* Global Functions
******************************************************************
*/
/*
******************************************************************
* - function name:	Analyzer()
*
* - description: 	Main analyzer code
*
* - parameter: 		char pointer to file path
*
* - return value: 	exit code
******************************************************************
*/
int Analyzer(char* path)
{
	int returnvalue = 0;
	unsigned int pathLen = strlen(path) + 1;
	
	char* FilePath = malloc(pathLen);

	if(FilePath == NULL)
	{
		return -1;
	}
	memcpy(FilePath, path, pathLen);
	
	// Get filename without path
	FilePathLen = pathLen;
	removeFilenameExtension(FilePath, &FilePathLen);

	// Path including /data
	DataPathLen = addStrings(&DataPath, FilePath, FilePathLen, "data", sizeof("data"), '\\');

	// File Name
	nameLen = removeFilePath(FilePath, FilePathLen, &name);
	nameSmall = stringAllSmall(name, nameLen);

	// Open files
	char* FullnameTemp = NULL;
	char* NameTemp = NULL;
	unsigned int NameLenTemp = 0;

	// Keys File
	createPath(&FullnameTemp, FilePath, FilePathLen, "Keys.csv", sizeof("Keys.csv"), '\\');
	KeyCsvFile = fopen(FullnameTemp, "w");
	free(FullnameTemp);

	// Data file
	NameLenTemp = addStrings(&NameTemp, nameSmall, nameLen, ".txt", sizeof(".txt"), '\0');
	createPath(&FullnameTemp, FilePath, FilePathLen, NameTemp, NameLenTemp, '\\');
	Txtfile = fopen(FullnameTemp, "w");
	free(FullnameTemp);
	free(NameTemp);

	if (KeyCsvFile == NULL || Txtfile == NULL)
	{
		printf("Error opening file!");
		returnvalue = -1;
	}
	else
	{
		// Write header to Csv file
		fprintf(KeyCsvFile, "Key,TypeCode,TypeCodeText,RawSize,CalcSize\n");

		if (parseFile(NULL, 0, path, pathLen, AnalyzerWrite))
		{
			printf("Error parsing file!");
			returnvalue = -1;
		}

		// Close files
		fclose(KeyCsvFile);
		fclose(Txtfile);
	}

	// Cleanup
	free(FilePath); // also clears name
	free(nameSmall);
	free(DataPath);
	KeyCsvFile = NULL;
	Txtfile = NULL;
	name = NULL;
	nameSmall = NULL;
	nameLen = 0;
	DataPath = NULL;
	DataPathLen = 0;
	return returnvalue;
}

/*
******************************************************************
* Local Functions
******************************************************************
*/
/*
******************************************************************
* - function name:	AnalyzerWrite()
*
* - description: 	Stores keys to file
*
* - parameter: 		file pointer; Key; length of key
*
* - return value: 	-
******************************************************************
*/
void AnalyzerWrite(FILE* sourceFile, char* Key, unsigned int KeyLen)
{
	FILE* Datafile = NULL;
	char* NameTemp = NULL;
	key_struct* Data = NULL;

	char* FullnameTemp = NULL;
	unsigned int NameLenTemp = 0;

	// Get Data
	Data = ParseKey(sourceFile);

	// Data file
	NameLenTemp = addStrings(&NameTemp, Key, KeyLen, ".txt", sizeof(".txt"), '\0');
	createPath(&FullnameTemp, DataPath, DataPathLen, NameTemp, NameLenTemp, '\\');
	Datafile = fopen(FullnameTemp, "w");
	free(FullnameTemp);
	free(NameTemp);

	// Write data
	fprintf(Txtfile, "%s\n", Key);
	fprintf(Datafile, "Key:\t\t[%s]\n", Key);
	fprintf(Txtfile, "\tKey:\t\t[%s]\n", Key);
	fprintf(Datafile, "RawSize:\t[%d]\n", Data->Length);
	fprintf(Txtfile, "\tRawSize:\t[%d]\n", Data->Length);
	fprintf(Datafile, "CalcSize:\t[%d]\n", Data->LengthCalc);
	fprintf(Txtfile, "\tCalcSize:\t[%d]\n", Data->LengthCalc);
	fprintf(Datafile, "Typecode:\t[%d]\n", Data->Typecode);
	fprintf(Txtfile, "\tTypecode:\t[%d]\n", Data->Typecode);
	switch (Data->Typecode)
	{
	case typecode_String:
		fprintf(KeyCsvFile, "%s,%d,String,%d,%d\n", Key, Data->Typecode, Data->Length, Data->LengthCalc);
		fprintf(Datafile, "Type:\t\t[String]\n");
		fprintf(Txtfile, "\tType:\t\t[String]\n");
		fprintf(Datafile, "Payload:\n");
		fprintf(Txtfile, "\tPayload:\n");
		for (unsigned int i = 0; i < Data->LengthCalc; i++)
		{
			fprintf(Datafile, "\t%d:\t[%s]\n", i + 1, ((string_struct*)(Data->Data))[i].Text);
			fprintf(Txtfile, "\t\t%d:\t[%s]\n", i + 1, ((string_struct*)(Data->Data))[i].Text);
		}
		break;
	case typecode_IntArray:
		fprintf(KeyCsvFile, "%s,%d,IntArray,%d,%d\n", Key, Data->Typecode, Data->Length, Data->LengthCalc);
		fprintf(Datafile, "Type:\t\t[IntArray]\n");
		fprintf(Txtfile, "\tType:\t\t[IntArray]\n");
		for (unsigned int i = 0; i < Data->LengthCalc; i++)
		{
			fprintf(Datafile, "\t%d:\n", i + 1);
			fprintf(Txtfile, "\t\t%d:\n", i + 1);
			for (unsigned int j = 0; j < ((int_array_struct*)(Data->Data))[i].Length; j++)
			{
				fprintf(Datafile, "\t\t%d:\t[%08X : %d]\n", j + 1, ((int_array_struct*)(Data->Data))[i].Data[j].u32[0], ((int_array_struct*)(Data->Data))[i].Data[j].u32[0]);
				fprintf(Txtfile, "\t\t\t%d:\t[%08X : %d]\n", j + 1, ((int_array_struct*)(Data->Data))[i].Data[j].u32[0], ((int_array_struct*)(Data->Data))[i].Data[j].u32[0]);
			}
		}
		break;
	case typecode_UID:
		fprintf(KeyCsvFile, "%s,%d,UID,%d,%d\n", Key, Data->Typecode, Data->Length, Data->LengthCalc);
		fprintf(Datafile, "Type:\t\t[UID]\n");
		fprintf(Txtfile, "\tType:\t\t[UID]\n");
		fprintf(Datafile, "Payload:\n");
		fprintf(Txtfile, "\tPayload:\n");
		for (unsigned int i = 0; i < Data->LengthCalc; i++)
		{
			fprintf(Datafile, "\t%d:\t[0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X ", i + 1, ((uid_union*)(Data->Data))[i].UID8[0], ((uid_union*)(Data->Data))[i].UID8[1], ((uid_union*)(Data->Data))[i].UID8[2], ((uid_union*)(Data->Data))[i].UID8[3], ((uid_union*)(Data->Data))[i].UID8[4], ((uid_union*)(Data->Data))[i].UID8[5], ((uid_union*)(Data->Data))[i].UID8[6], ((uid_union*)(Data->Data))[i].UID8[7]);
			fprintf(Txtfile, "\t\t%d:\t[0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X ", i + 1, ((uid_union*)(Data->Data))[i].UID8[0], ((uid_union*)(Data->Data))[i].UID8[1], ((uid_union*)(Data->Data))[i].UID8[2], ((uid_union*)(Data->Data))[i].UID8[3], ((uid_union*)(Data->Data))[i].UID8[4], ((uid_union*)(Data->Data))[i].UID8[5], ((uid_union*)(Data->Data))[i].UID8[6], ((uid_union*)(Data->Data))[i].UID8[7]);
			fprintf(Datafile, ":: Owner: 0x%08X, ID: 0x%02X%04X, Type: 0x%02X => ", ((uid_union*)(Data->Data))[i].UID_Splitt.UID_Owner, ((uid_union*)(Data->Data))[i].UID_Splitt.UID_ID_MSB, ((uid_union*)(Data->Data))[i].UID_Splitt.UID_ID_LSB, ((uid_union*)(Data->Data))[i].UID_Splitt.UID_Type);
			fprintf(Txtfile, ":: Owner: 0x%08X, ID: 0x%02X%04X, Type: 0x%02X => ", ((uid_union*)(Data->Data))[i].UID_Splitt.UID_Owner, ((uid_union*)(Data->Data))[i].UID_Splitt.UID_ID_MSB, ((uid_union*)(Data->Data))[i].UID_Splitt.UID_ID_LSB, ((uid_union*)(Data->Data))[i].UID_Splitt.UID_Type);
			fprintf(Datafile, printUidType(((uid_union*)(Data->Data))[i].UID_Splitt.UID_Type));
			fprintf(Txtfile, printUidType(((uid_union*)(Data->Data))[i].UID_Splitt.UID_Type));
			fprintf(Datafile, " ]\n");
			fprintf(Txtfile, " ]\n");
		}
		break;
	case typecode_SUID:
		fprintf(KeyCsvFile, "%s,%d,SUID,%d,%d\n", Key, Data->Typecode, Data->Length, Data->LengthCalc);
		fprintf(Datafile, "Type:\t\t[SUID]\n");
		fprintf(Txtfile, "\tType:\t\t[SUID]\n");
		for (unsigned int i = 0; i < Data->LengthCalc; i++)
		{
			fprintf(Datafile, "\t%d:\t[%08X %08X %08X %08X : %d %d %d %d]\n", i + 1, ((LongLongData*)(Data->Data))[i].u32[0], ((LongLongData*)(Data->Data))[i].u32[1], ((LongLongData*)(Data->Data))[i].u32[2], ((LongLongData*)(Data->Data))[i].u32[3], ((LongLongData*)(Data->Data))[i].u32[0], ((LongLongData*)(Data->Data))[i].u32[1], ((LongLongData*)(Data->Data))[i].u32[2], ((LongLongData*)(Data->Data))[i].u32[3]);
			fprintf(Txtfile, "\t\t%d:\t[%08X %08X %08X %08X : %d %d %d %d]\n", i + 1, ((LongLongData*)(Data->Data))[i].u32[0], ((LongLongData*)(Data->Data))[i].u32[1], ((LongLongData*)(Data->Data))[i].u32[2], ((LongLongData*)(Data->Data))[i].u32[3], ((LongLongData*)(Data->Data))[i].u32[0], ((LongLongData*)(Data->Data))[i].u32[1], ((LongLongData*)(Data->Data))[i].u32[2], ((LongLongData*)(Data->Data))[i].u32[3]);
		}
		break;
	case typecode_Int:
		fprintf(KeyCsvFile, "%s,%d,Int,%d,%d\n", Key, Data->Typecode, Data->Length, Data->LengthCalc);
		fprintf(Datafile, "Type:\t\t[Int]\n");
		fprintf(Txtfile, "\tType:\t\t[Int]\n");
		fprintf(Datafile, "Payload:\n");
		fprintf(Txtfile, "\tPayload:\n");
		for (unsigned int i = 0; i < Data->LengthCalc; i++)
		{
			fprintf(Datafile, "\t%d:\t[%08X : %d]\n", i + 1, ((IntData*)(Data->Data))[i].u32[0], ((IntData*)(Data->Data))[i].u32[0]);
			fprintf(Txtfile, "\t\t%d:\t[%08X : %d]\n", i + 1, ((IntData*)(Data->Data))[i].u32[0], ((IntData*)(Data->Data))[i].u32[0]);
		}
		break;
	case typecode_Long:
		fprintf(KeyCsvFile, "%s,%d,Long,%d,%d\n", Key, Data->Typecode, Data->Length, Data->LengthCalc);
		fprintf(Datafile, "Type:\t\t[Long]\n");
		fprintf(Txtfile, "\tType:\t\t[Long]\n");
		for (unsigned int i = 0; i < Data->LengthCalc; i++)
		{
			fprintf(Datafile, "\t%d:\t[%08X %08X : %d %d]\n", i + 1, ((LongData*)(Data->Data))[i].u32[0], ((LongData*)(Data->Data))[i].u32[1], ((LongData*)(Data->Data))[i].u32[0], ((LongData*)(Data->Data))[i].u32[1]);
			fprintf(Txtfile, "\t\t%d:\t[%08X %08X : %d %d]\n", i + 1, ((LongData*)(Data->Data))[i].u32[0], ((LongData*)(Data->Data))[i].u32[1], ((LongData*)(Data->Data))[i].u32[0], ((LongData*)(Data->Data))[i].u32[1]);
		}
		break;
	case typecode_LongLong:
		fprintf(KeyCsvFile, "%s,%d,LongLong,%d,%d\n", Key, Data->Typecode, Data->Length, Data->LengthCalc);
		fprintf(Datafile, "Type:\t\t[LongLong]\n");
		fprintf(Txtfile, "\tType:\t\t[LongLong]\n");
		for (unsigned int i = 0; i < Data->LengthCalc; i++)
		{
			char temp1[20];
			char temp2[20];
			char temp3[20];
			time_t time = ((TimeData*)(Data->Data))[i].u32[0];
			strftime(temp1, 20, "%Y-%m-%d %H:%M:%S", localtime(&time));
			time = ((TimeData*)(Data->Data))[i].u32[1];
			strftime(temp2, 20, "%Y-%m-%d %H:%M:%S", localtime(&time));
			time = ((TimeData*)(Data->Data))[i].u32[2];
			strftime(temp3, 20, "%Y-%m-%d %H:%M:%S", localtime(&time));

			fprintf(Datafile, "\t%d:\t[%08X %08X %08X %08X :: %d %d %d %d ::  %s   %s   %s ]\n", i + 1, ((LongLongData*)(Data->Data))[i].u32[0], ((LongLongData*)(Data->Data))[i].u32[1], ((LongLongData*)(Data->Data))[i].u32[2], ((LongLongData*)(Data->Data))[i].u32[3], ((LongLongData*)(Data->Data))[i].u32[0], ((LongLongData*)(Data->Data))[i].u32[1], ((LongLongData*)(Data->Data))[i].u32[2], ((LongLongData*)(Data->Data))[i].u32[3], temp1, temp2, temp3);
			fprintf(Txtfile, "\t\t%d:\t[%08X %08X %08X %08X :: %d %d %d %d ::  %s   %s   %s ]\n", i + 1, ((LongLongData*)(Data->Data))[i].u32[0], ((LongLongData*)(Data->Data))[i].u32[1], ((LongLongData*)(Data->Data))[i].u32[2], ((LongLongData*)(Data->Data))[i].u32[3], ((LongLongData*)(Data->Data))[i].u32[0], ((LongLongData*)(Data->Data))[i].u32[1], ((LongLongData*)(Data->Data))[i].u32[2], ((LongLongData*)(Data->Data))[i].u32[3], temp1, temp2, temp3);
		}
		break;
	case typecode_Time:
		fprintf(KeyCsvFile, "%s,%d,Time,%d,%d\n", Key, Data->Typecode, Data->Length, Data->LengthCalc);
		fprintf(Datafile, "Type:\t\t[Time]\n");
		fprintf(Txtfile, "\tType:\t\t[Time]\n");
		for (unsigned int i = 0; i < Data->LengthCalc; i++)
		{
			char temp1[20];
			char temp2[20];
			char temp3[20];
			time_t time = ((TimeData*)(Data->Data))[i].u32[0];
			strftime(temp1, 20, "%Y-%m-%d %H:%M:%S", localtime(&time));
			time = ((TimeData*)(Data->Data))[i].u32[1];
			strftime(temp2, 20, "%Y-%m-%d %H:%M:%S", localtime(&time));
			time = ((TimeData*)(Data->Data))[i].u32[2];
			strftime(temp3, 20, "%Y-%m-%d %H:%M:%S", localtime(&time));

			fprintf(Datafile, "\t%d:\t[%08X %08X %08X :: %d %d %d ::  %s   %s   %s ]\n", i + 1, ((TimeData*)(Data->Data))[i].u32[0], ((TimeData*)(Data->Data))[i].u32[1], ((TimeData*)(Data->Data))[i].u32[2], ((TimeData*)(Data->Data))[i].u32[0], ((TimeData*)(Data->Data))[i].u32[1], ((TimeData*)(Data->Data))[i].u32[2], temp1, temp2, temp3);
			fprintf(Txtfile, "\t\t%d:\t[%08X %08X %08X :: %d %d %d ::  %s   %s   %s ]\n", i + 1, ((TimeData*)(Data->Data))[i].u32[0], ((TimeData*)(Data->Data))[i].u32[1], ((TimeData*)(Data->Data))[i].u32[2], ((TimeData*)(Data->Data))[i].u32[0], ((TimeData*)(Data->Data))[i].u32[1], ((TimeData*)(Data->Data))[i].u32[2], temp1, temp2, temp3);
		}
		break;
	case typecode_GUID:
		fprintf(KeyCsvFile, "%s,%d,GUID,%d,%d\n", Key, Data->Typecode, Data->Length, Data->LengthCalc);
		fprintf(Datafile, "Type:\t\t[GUID]\n");
		fprintf(Txtfile, "\tType:\t\t[GUID]\n");
		break;
	default:
		fprintf(KeyCsvFile, "%s,%d,Unknown,%d,%d\n", Key, Data->Typecode, Data->Length, Data->LengthCalc);
		fprintf(Datafile, "Type:\t\t[Unknown]\n");
		fprintf(Txtfile, "\tType:\t\t[Unknown]\n");
		break;
	}
	fprintf(Txtfile, "\n\n");

	// Close data file
	fclose(Datafile);
	InitKey(&Data);
}
