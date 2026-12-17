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
#include "uid.h"
#include <stdio.h>		// Required for fprint, fopen, ...
#include <stdlib.h>		// Required for calloc to work properly
#include <stdint.h>		// Required for int32_t, uint32_t, ...
#include <string.h>		// Required for strcmp
#include "stringutil.h"	// Required for assemblePath

/*
******************************************************************
* Defines
******************************************************************
*/
#define UID_FILE "uids"

/*
******************************************************************
* Function Prototypes 
******************************************************************
*/

/*
******************************************************************
* Global Variables
******************************************************************
*/
const char* text_uid_type[] = {
	[0x00] = "unknown",
	[0x01] = "unknown",
	[0x02] = "unknown",
	[0x03] = "CnfgUID",
	[0x04] = "PathUID",
	[0x05] = "BlkUID",
	[0x06] = "CmpUID",
	[0x07] = "BSymUID",
	[0x08] = "ISymUID",
	[0x09] = "PinUID",
	[0x0A] = "BPinUID",
	[0x0B] = "IPinUID",
	[0x0C] = "INetUID",
	[0x0D] = "FNetUID",
	[0x0E] = "PNetUID",
	[0x0F] = "XtrUID",
	[0x10] = "BusUID",
	[0x11] = "unknown",
	[0x12] = "unknown",
	[0x13] = "unknown",
	[0x14] = "unknown",
	[0x15] = "DesignUID",
	[0x16] = "ConstUID",
	[0x17] = "LayerUID",
	[0x18] = "NetClassUID",
	[0x19] = "ClearRuleUID",
	[0x1A] = "ConstraintClassUID",
	[0x1B] = "ViaSpanUID",
	[0x1C] = "GenClearClassUID",
	[0x1D] = "PartTechUID",
	[0x1E] = "unknown",
	[0x1F] = "C2CClearUID",
	[0x20] = "unknown",
	[0x21] = "unknown",
	[0x22] = "unknown",
	[0x23] = "unknown",
	[0x24] = "unknown",
	[0x25] = "SchemeUID",
	[0x26] = "SchemeNetClassRuleUID",
	[0x27] = "ViaAssignUID",
	[0x28] = "LayerRuleUIDUID",
	[0x29] = "SchemaClearRuleUID",
	[0x2A] = "LayerClearRuleUID",
	[0x2B] = "GenObjTypeUID",
	[0x2C] = "GenCompObjUID",
	[0x2D] = "unknown",
	[0x2E] = "DiffPairUID",
	[0x2F] = "ElectricalNetUID",
	[0x30] = "PinPairUID",
	[0x31] = "PhysicalNetUID",
	[0x32] = "FromToUID",
	[0x33] = "ComponentUID",
	[0x34] = "CesPinUID",
	[0x35] = "PartUID",
	[0x36] = "PartPinUID",
	[0x37] = "NetDxdUID",
	[0x38] = "LineUID",
	[0x39] = "CircleUID",
	[0x3A] = "ArcUID",
	[0x3B] = "RectangleUID",
	[0x3C] = "TextUID",
	[0x3D] = "unknown",
	[0x3E] = "ViaUID",
	[0x3F] = "CESconfigUID",
	[0x40] = "unknown",
	[0x41] = "unknown",
	[0x42] = "unknown",
	[0x43] = "unknown",
	[0x44] = "unknown",
	[0x45] = "GroupUID",
	[0x46] = "unknown",
	[0x47] = "unknown",
	[0x48] = "unknown",
	[0x49] = "unknown",
	[0x4A] = "unknown",
	[0x4B] = "unknown",
	[0x4C] = "unknown",
	[0x4D] = "unknown",
	[0x4E] = "unknown",
	[0x4F] = "unknown",
	[0x50] = "unknown",
	[0x51] = "unknown",
	[0x52] = "unknown",
	[0x53] = "unknown",
	[0x54] = "unknown",
	[0x55] = "unknown",
	[0x56] = "GraphicalStyleUID",
	
	"unknown", // Last element
};

/*
******************************************************************
* Global Functions
******************************************************************
*/
/*
******************************************************************
* - function name:	ReadUidFile()
*
* - description: 	Reads UID file
*
* - parameter: 		pointer to source file
*
* - return value: 	-
******************************************************************
*/
int ReadUidFile(char* path, uint32_t pathlength)
{
    return 0;
    FILE* sourceFile;
    uint32_t Len;
    uid_union UID;
    uint8_t type;
	uint16_t blockID;
    int8_t temp8;
    int8_t temp16;

    // Open file
    sourceFile = myfopen("rb", path, pathlength, UID_FILE, sizeof(UID_FILE), DIR_SEPARATOR);
    if (sourceFile != 0)
    {
        uint32_t FileStart = ftell(sourceFile);
        fseek(sourceFile, 0, SEEK_END);
        uint32_t FileEnd = ftell(sourceFile);
        fseek(sourceFile, FileStart, SEEK_SET);
        uint32_t entries = 0;
           
        // Iterate over whole file
		while(ftell(sourceFile) < FileEnd)
		{
            entries++;
            (void)!fread(&Len, sizeof(uint32_t), 1, sourceFile);
            myPrint("Entry 0x%02X Size 0x%02X\n", entries, Len);
            for(uint32_t i = 0; i < Len; i++)
            {


                (void)!fread(&type, sizeof(uint8_t), 1, sourceFile);
                
                myPrint("\tType 0x%02X", type);
                //(void)!fread(&UID.UID_Splitt.UID_Type, sizeof(uint8_t), 1, sourceFile);
                switch(type)
                {
                    case 0x70:
                    case 0x71:
					(void)!fread(&UID.UID_Splitt.UID_Owner, sizeof(uint8_t), 1, sourceFile);
					(void)!fread(&UID.UID_Splitt.UID_ID_LSB, sizeof(uint16_t), 1, sourceFile);
                    (void)!fread(&UID.UID_Splitt.UID_Type, sizeof(uint8_t), 1, sourceFile);
                    myPrint(" Owner: 0x%02X, ID: 0x%04X, Type: 0x%02X : ", (uint8_t)UID.UID_Splitt.UID_Owner, UID.UID_Splitt.UID_ID_LSB, UID.UID_Splitt.UID_Type);
                    myPrint(printUidType(UID.UID_Splitt.UID_Type));
                    tempPrint(2, sourceFile);
                    break;

                    case 0x64: // Repeated header
                    case 0x61:
					//(void)!fread(&blockID, sizeof(uint16_t), 1, sourceFile);
					(void)!fread(&UID.UID_Splitt.UID_Owner, sizeof(uint8_t), 1, sourceFile);
					(void)!fread(&UID.UID_Splitt.UID_ID_LSB, sizeof(uint16_t), 1, sourceFile);
                    (void)!fread(&UID.UID_Splitt.UID_Type, sizeof(uint8_t), 1, sourceFile);
                    myPrint(" Owner: 0x%02X, ID: 0x%04X, Type: 0x%02X : ", (uint8_t)UID.UID_Splitt.UID_Owner, UID.UID_Splitt.UID_ID_LSB, UID.UID_Splitt.UID_Type);
                    myPrint(printUidType(UID.UID_Splitt.UID_Type));
                    tempPrint(3, sourceFile);
                    break;
                    case 0x65:
					(void)!fread(&UID.UID_Splitt.UID_Owner, sizeof(uint8_t), 1, sourceFile);
					(void)!fread(&UID.UID_Splitt.UID_ID_LSB, sizeof(uint16_t), 1, sourceFile);
                    (void)!fread(&UID.UID_Splitt.UID_Type, sizeof(uint8_t), 1, sourceFile);
                    myPrint(" Owner: 0x%02X, ID: 0x%04X, Type: 0x%02X : ", (uint8_t)UID.UID_Splitt.UID_Owner, UID.UID_Splitt.UID_ID_LSB, UID.UID_Splitt.UID_Type);
                    myPrint(printUidType(UID.UID_Splitt.UID_Type));
                    tempPrint(4, sourceFile);
                    break;
                    case 0x67:
                    (void)!fread(&UID.UID_Splitt.UID_Owner, sizeof(uint8_t), 1, sourceFile);
					(void)!fread(&UID.UID_Splitt.UID_ID_LSB, sizeof(uint16_t), 1, sourceFile);
                    (void)!fread(&UID.UID_Splitt.UID_Type, sizeof(uint8_t), 1, sourceFile);
                    myPrint(" Owner: 0x%02X, ID: 0x%04X, Type: 0x%02X : ", (uint8_t)UID.UID_Splitt.UID_Owner, UID.UID_Splitt.UID_ID_LSB, UID.UID_Splitt.UID_Type);
                    myPrint(printUidType(UID.UID_Splitt.UID_Type));
                    tempPrint(7, sourceFile);
                    break;
                    case 0x41:
                    tempPrint(9, sourceFile);
                    break;
                    case 0xB1:
                    (void)!fread(&temp8, sizeof(int8_t), 1, sourceFile);
                    UID.UID_Splitt.UID_Owner += temp8;
                    (void)!fread(&temp16, sizeof(int16_t), 1, sourceFile);
                    UID.UID_Splitt.UID_ID_LSB += temp16;
                    myPrint(" Owner: 0x%02X, ID: 0x%04X, Type: 0x%02X : ", (uint8_t)UID.UID_Splitt.UID_Owner, UID.UID_Splitt.UID_ID_LSB, UID.UID_Splitt.UID_Type);
                    myPrint(printUidType(UID.UID_Splitt.UID_Type));
                    tempPrint(1, sourceFile);
                    break;
                    case 0xA1: // Repeated value
                    (void)!fread(&temp8, sizeof(int8_t), 1, sourceFile);
                    UID.UID_Splitt.UID_Owner += temp8;
                    (void)!fread(&temp16, sizeof(int16_t), 1, sourceFile);
                    UID.UID_Splitt.UID_ID_LSB += temp16;
                    myPrint(" Owner: 0x%02X, ID: 0x%04X, Type: 0x%02X : ", (uint8_t)UID.UID_Splitt.UID_Owner, UID.UID_Splitt.UID_ID_LSB, UID.UID_Splitt.UID_Type);
                    myPrint(printUidType(UID.UID_Splitt.UID_Type));
                    tempPrint(2, sourceFile);
                    break;
                    case 0xA4:
                    tempPrint(5, sourceFile);
                    break;
                    case 0xA5:
                    tempPrint(6, sourceFile);
                    break;
                    case 0xA7:
                    tempPrint(9, sourceFile);
                    break;
                    case 0x87:
                    tempPrint(11, sourceFile);
                    break;
                    case 0x47:
                    tempPrint(13, sourceFile);
                    break;
                    case 0xF1:
                    tempPrint(5, sourceFile);
                    break;
                    case 0x51:
					(void)!fread(&UID.UID_Splitt.UID_Owner, sizeof(uint8_t), 1, sourceFile);
					(void)!fread(&UID.UID_Splitt.UID_ID_LSB, sizeof(uint16_t), 1, sourceFile);
                    (void)!fread(&UID.UID_Splitt.UID_Type, sizeof(uint8_t), 1, sourceFile);
                    myPrint(" Owner: 0x%02X, ID: 0x%04X, Type: 0x%02X : ", (uint8_t)UID.UID_Splitt.UID_Owner, UID.UID_Splitt.UID_ID_LSB, UID.UID_Splitt.UID_Type);
                    myPrint(printUidType(UID.UID_Splitt.UID_Type));
                    tempPrint(4, sourceFile);
                    break;
                    case 0xD1:
                    tempPrint(4, sourceFile);
                    break;
                    case 0x91:
                    tempPrint(6, sourceFile);
                    break;
                    case 0xE4: // repeated entry
                    tempPrint(3, sourceFile);
					//UID.UID_Splitt.UID_ID_LSB
					//myPrint("Owner: 0x%02X, ID: 0x%04X, Type: 0x%02X : ", UID.UID_Splitt.UID_Owner, UID.UID_Splitt.UID_ID_LSB, UID.UID_Splitt.UID_Type);
                    //myPrint(printUidType(UID.UID_Splitt.UID_Type));
                    //myPrint("\n");
                    break;
                    case 0xE5:
                    tempPrint(4, sourceFile);
                    break;
                    case 0xE9:
                    tempPrint(5, sourceFile);
                    break;
                    case 0xCB:
                    tempPrint(10, sourceFile);
                    break;
                    break;
                    case 0x03:
                    tempPrint(3, sourceFile);
                    break;
                    case 0x01:
                    tempPrint(3, sourceFile);
                    break;

                    default:
                    myPrint("Unknown UID code 0x%02X @ 0x%02X!\n", type, ftell(sourceFile) - FileStart - 1);
                    fclose(sourceFile);
                    return -1;
                    break;

                }
                myPrint("\n");
            }
        }
        uint32_t Addr = ftell(sourceFile) - FileStart;

        fclose(sourceFile);
        return 0;
    }
	else
	{
		myPrint("Failed to open [%s%c%s]!\n", path, DIR_SEPARATOR, UID_FILE);
		return -1;
	}
}

/*
******************************************************************
* - function name:	printUidType()
*
* - description: 	returns the uid type as string
*
* - parameter: 		uid type
*
* - return value: 	string as char pointer
******************************************************************
*/
const char* printUidType(enum uid_type_enum type)
{
	if(type >= UIDSize)
	{
		type = UIDSize;
	}
	return text_uid_type[type];
}
