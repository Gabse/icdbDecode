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
#include "list.h"
#include <stdlib.h>		// Required for calloc to work properly
#include <stdio.h>		// Required for memcpy
#include <string.h>		// Required for memcpy


/*
******************************************************************
* Global Functions
******************************************************************
*/

/*
******************************************************************
* - function name:	list_init()
*
* - description: 	initailizes a new list
*
* - parameter: 		-
*
* - return value: 	pointer to first list element;
******************************************************************
*/
list_struct* list_init()
{
	list_struct* list = NULL;
	list = calloc(1, sizeof(list_struct)); // Reserve memory
	if (list != NULL)
	{
		// Add head and tail element
		list->head = calloc(1, sizeof(list_element_struct)); // Reserve memory
		list->tail = calloc(1, sizeof(list_element_struct)); // Reserve memory
		if (list->head != NULL && list->tail != NULL)
		{
			list->head->previous_element = NULL;			// Link element
			list->head->next_element = list->tail;			// Terminate list
			list->tail->previous_element = list->head;		// Link element back
			list->tail->next_element = NULL;				// Terminate list
			list->head->data = list->tail->data = NULL;		// Zero data of next element
			list->head->length =list->tail->length = 0;		// Zero length of next element
		}
		list->element_num  = list->total_size = 0;
	}
	return list;
}

/*
******************************************************************
* - function name:	list_address()
*
* - description: 	returns the memory address of a specific list element
*
* - parameter: 		pointer to list; index to element
*
* - return value: 	memory address of specified or last element
******************************************************************
*/
void* list_address(list_struct* list, unsigned int address)
{
	if(address >= list->element_num)	// end of list
	{
		return list->tail->previous_element;
	}
	else if(address > (list->element_num / 2))	// itterate from tail to head
	{
		list_element_struct* list_element = list->tail->previous_element;
		unsigned int element = list->element_num;
		while (list_element->previous_element != NULL && element > address) // Iterate to element
		{
			list_element = list_element->previous_element;		// Go to next entry
			element--;											// Count up list elements
		}
		return list_element;
	}
	else // itterate from head to tail
	{
		list_element_struct* list_element = list->head;
		int element = 0;
		while (list_element->next_element != NULL && element < address + 1) // Iterate to element
		{
			list_element = list_element->next_element;			// Go to next entry
			element++;											// Count up list elements
		}
		return list_element;
	}
}

/*
******************************************************************
* - function name:	list_size()
*
* - description: 	count the total payload size of a list
*
* - parameter: 		pointer to list
*
* - return value: 	size
******************************************************************
*/
unsigned int list_size(list_struct* list)
{
	return list->total_size;
}

/*
******************************************************************
* - function name:	list_elements()
*
* - description: 	count the number of entry�s in a list
*
* - parameter: 		pointer to list
*
* - return value: 	number of elements in this list
******************************************************************
*/
unsigned int list_elements(list_struct* list)
{
	return list->element_num;
}

/*
******************************************************************
* - function name:	list_append()
*
* - description: 	appends data to the end of a list
*
* - parameter: 		pointer to list; pointer to data; size of data
*
* - return value: 	number of elements in this list
******************************************************************
*/
unsigned int list_append(list_struct* list, void* element, unsigned int size)
{
	list_add(list, 0xFFFFFFFF, element, size);	// Append to list
	return list->element_num;					// Return size of list
}

/*
******************************************************************
* - function name:	list_add()
*
* - description: 	adds an element to an arbitrary position of a list
*
* - parameter: 		pointer to list; index into list; pointer to data; size of data
*
* - return value: 	-
******************************************************************
*/
void list_add(list_struct* list, unsigned int address, void* element, unsigned int size)
{
	list_add_idx(list, list_address(list, address), element, size);
}

/*
******************************************************************
* - function name:	list_add_idx()
*
* - description: 	adds an element after the passed element
*
* - parameter: 		pointer to list; index into list; pointer to data; size of data
*
* - return value: 	-
******************************************************************
*/
void list_add_idx(list_struct* list, list_element_struct* currentelement, void* element, unsigned int size)
{
	list_element_struct* newelement = calloc(1, sizeof(list_element_struct));	// Reserve memory for new element
	if (newelement != NULL)
	{
		// New data
		if(size > 0)
		{
			newelement->data = calloc(size, sizeof(char));		// Reserve memory for data
			if(newelement->data != NULL)
			{
				memcpy(newelement->data, element, size);		// Copy over data
			}
		}
		else
		{
			newelement->data = NULL;
		}
		newelement->length = size;								// Store size of data to new list entry

		// Insert newelement after currentelement in the list
		newelement->next_element = currentelement->next_element;
		newelement->previous_element = currentelement;

		((list_element_struct*)(newelement->previous_element))->next_element = newelement;
		((list_element_struct*)(newelement->next_element))->previous_element = newelement;
		list->element_num++;
		list->total_size += size;
	}
}

/*
******************************************************************
* - function name:	list_remove()
*
* - description: 	removes an element from an arbitrary position of a list
*
* - parameter: 		pointer to list; index into list
*
* - return value: 	-
******************************************************************
*/
void list_remove(list_struct* list, unsigned int address)
{
	list_element_struct* currentelement = list_address(list, address);	// Remove this element
	if(currentelement->data != NULL)
	{
		free(currentelement->data);
	}

	((list_element_struct*)(currentelement->next_element))->previous_element = currentelement->previous_element;
	((list_element_struct*)(currentelement->previous_element))->next_element = currentelement->next_element;

	list->total_size -= currentelement->length;
	list->element_num--;
	free(currentelement);
}

/*
******************************************************************
* - function name:	list_get()
*
* - description: 	returns the data and length of a list element
*
* - parameter: 		pointer to list; index into list; pointer to where the data is
*
* - return value: 	-
******************************************************************
*/
unsigned int list_get(list_struct* list, unsigned int address, void** destination)
{
	list_element_struct* currentelement = list_address(list, address);	// Get element
	*destination = currentelement->data;
	return currentelement->length;
}

/*
******************************************************************
* - function name:	list_cleanup()
*
* - description: 	recursively removes list
*
* - parameter: 		pointer to list
*
* - return value: 	-
******************************************************************
*/
void list_cleanup(list_struct** list)
{
	list_element_struct* list_element = (*list)->head;
	list_element_struct* nextlist = NULL;
	while (list_element != NULL)			// Iterate over whole list
	{
		nextlist = list_element->next_element;	// Backup next entry address
		if (list_element->data != NULL)
		{
			free(list_element->data);		// Free data
		}
		free(list_element);					// Free list element
		list_element = nextlist;			// Jump to next list entry
	}
	free(*list);					// Free list element
	*list = NULL;					// Clear head element
}

/*
******************************************************************
* - function name:	list_to_memblk()
*
* - description: 	transforms a list into a block of memory
*
* - parameter: 		pointer to list; pointer pointer to where to put the data
*
* - return value: 	size of block
******************************************************************
*/
unsigned int list_to_memblk(list_struct* list, void** destination)
{
	list_element_struct* entry = list->head->next_element;
	unsigned int totalsize = 0;
	*destination = calloc(list->total_size, sizeof(char));	// Reserve memory for entire data
	if(*destination == NULL)
	{
		return 0;
	}
	while (entry != list->tail)				// Iterate over whole list
	{
		if(entry->data != NULL)
		{
			memcpy(*destination + totalsize, entry->data, entry->length);	// Append data from list to complete data block
		}
		totalsize += entry->length;			// Inc size
		entry = entry->next_element;		// Jump to next entry
	}
	return list->total_size;
}

/*
******************************************************************
* - function name:	list_add_order()
*
* - description: 	adds a new list entry in order
*
* - parameter: 		pointer to list; pointer to data, lenth of data, qualifier function pointer
*
* - return value: 	-
******************************************************************
*/
void list_add_order(list_struct* list, void* data, unsigned int DataLen, int(*Qualifier)(void*, void*))
{
	list_element_struct* list_element = list->head->next_element;
	while (list_element->next_element != NULL) 	// Iterate to element
	{
		if(list_element->data != NULL)
		{
			int comp = Qualifier(list_element->data, data);
			if (comp == 0) 		// Key already in list
			{
				return;
			}
			else if (comp > 0) 	// Append keys to list in alphabetic order
			{
				list_add_idx(list, list_element, data, DataLen);
				return;
			}
		}
		list_element = list_element->next_element;	// Go to next entry
	}
	list_add_idx(list, list_element->previous_element, data, DataLen); // Add to end of list
}

/*
******************************************************************
* - function name:	StringCompare()
*
* - description: 	Swrapper for strcmp to pass as function pointer
*
* - parameter: 		String 1, String 2
*
* - return value: 	compare result
******************************************************************
*/
int StringCompare(void* String1, void* String2)
{
	return strcmp(String1, String2);
}
