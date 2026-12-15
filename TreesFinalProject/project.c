/*
* FILE			    : project.c
* PROJECT	        : Group Project - Managing Products with Trees
* PROGRAMMER		: Justin Li
* FIRST VERSION		: 12/15/2026
* DESCRIPTION		:
*	This file contains the code for the program's entire functionality
*/

#include <stdio.h>

// we can assume the country will not be over 20 chars, 
// the maximum number of chars we can have in one line is: 20 + 1 + 5 + 1 + 4
// because the max we can have is (20 character name,50000,2000)
// so we will allocate 31 + 5 to be safe (and include \0, \r, \n)
#define LINE_BUFFER_SIZE 36

/*
* FUNCTION		    : cleanInputBuffer
* DESCRIPTION		:
*	Consumes all characters in the input buffer
* PARAMETERS		:
*	None
* RETURNS		    :
* 	void			: No return value
*/
void cleanInputBuffer() {
	int ch;
	while ((ch = getchar()) != '\n' && ch != EOF) {}
}

/*
* FUNCTION		    : main
* DESCRIPTION		:
*	The entrypoint of the program
* PARAMETERS		:
*	None
* RETURNS		    :
* 	int 	    	: Whether the execution was successsful
*/
int main() {
	FILE* couriersFile = fopen("couriers.txt", "r");
	if (couriersFile == NULL) {
		printf("Error: Failed to open the couriers.txt\n");

		return 1;
	}

	char buffer[LINE_BUFFER_SIZE];
	while (fgets(buffer, sizeof(buffer), couriersFile) != NULL) {

	}

	return 0;
}