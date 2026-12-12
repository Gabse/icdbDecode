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
#ifndef _LIST_H
#define _LIST_H

/*
******************************************************************
* Structures
******************************************************************
*/
typedef struct list_element_struct
{
	void* previous_element;
	void* next_element;
	void* data;
	unsigned int length;
	unsigned int debug;
}list_element_struct;

typedef struct list_struct
{
	list_element_struct* head;
	list_element_struct* tail;
	unsigned int element_num;
	unsigned int total_size;
}list_struct;

/*
******************************************************************
* Global Variables
******************************************************************
*/
list_struct* list_init();
void* list_address(list_struct*, unsigned int);
unsigned int list_size(list_struct*);
unsigned int list_elements(list_struct*);
unsigned int list_append(list_struct*, void*, unsigned int);
void list_add(list_struct*, unsigned int, void*, unsigned int);
void list_add_idx(list_struct* list, list_element_struct* currentelement, void* element, unsigned int size);
void list_remove(list_struct*, unsigned int);
unsigned int list_get(list_struct*, unsigned int, void**);
void list_cleanup(list_struct**);
unsigned int list_to_memblk(list_struct* , void**);
void list_add_string_order(list_struct* list, char* string, unsigned int StringLen);

/*
******************************************************************
* Global Functions
******************************************************************
*/


#endif //_LIST_H
