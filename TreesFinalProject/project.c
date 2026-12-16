/*
* FILE			    : project.c
* PROJECT	        : Group Project - Managing Products with Trees
* PROGRAMMER		: Justin Li
* FIRST VERSION		: 12/15/2026
* DESCRIPTION		:
*	This file contains the code for the program's entire functionality
*/

#pragma warning(disable:4996)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define COUNTRY_MAX_LENGTH 20
#define WEIGHT_MAX_LENGTH 5
#define VALUE_MAX_LENGTH 7 // 4 + . and 2 decimal places

// we can assume the country will not be over 20 chars, 
// the maximum number of chars we can have in one line is: 20 + 1 + 5 + 1 + 7
// because the max we can have is (20 character name,50000,2000.00)
// so we will allocate 31 + 5 to be safe (and include \0, \r, \n)
#define LINE_BUFFER_SIZE 36

#define MENU_INPUT_BUFFER_SIZE 4

#define BUCKET_COUNT 127

struct ParcelNode {
	char* destination;
	int weight;
	float value;

	struct ParcelNode* left;
	struct ParcelNode* right;
};

struct CountryHashTable {
	struct ParcelNode* buckets[BUCKET_COUNT];
};

/*
* FUNCTION						: initializeHashTable
* DESCRIPTION					:
*	A function to allocate memory for a hash table and set all pointers to NULL
* PARAMETERS					:
*	None
* RETURNS						:
* 	struct CountryHashTable*	: The hash table that was created
*/
struct CountryHashTable* initializeHashTable() {
	struct CountryHashTable* hashTable = (struct CountryHashTable*)malloc(sizeof(struct CountryHashTable));
	if (hashTable == NULL) {
		printf("Error: Failed to allocate memory for hash table\n");
		exit(EXIT_FAILURE);
	}

	for (int i = 0; i < BUCKET_COUNT; i++) {
		hashTable->buckets[i] = NULL;
	}

	return hashTable;
}

/*
* FUNCTION		    : djb2Hash
* DESCRIPTION		:
*	This function implements the djb2 hash which allows for low chances of collision
* PARAMETERS		:
*	char* str		: The string to hash
* RETURNS		    :
* 	unsigned long	: The hashed result
*/
unsigned long djb2Hash(char* str) {
	unsigned long hash = 5381;

	int c;
	while (c = *str++) {
		hash = ((hash << 5) + hash) + c;
	}

	return hash;
}

/*
* FUNCTION				: createNewNode
* DESCRIPTION			:
*	This function creates a new parcel node
* PARAMETERS			:
*	char* destination	: The destination of the parcel
*	int weight			: The weight of the parcel in grams
*	float value			: The valuation of the parcel
* RETURNS				:
* 	struct ParcelNode*	: The newly created parcel node
*/
struct ParcelNode* createNewNode(char* destination, int weight, float value) {
	struct ParcelNode* newNode = (struct ParcelNode*)malloc(sizeof(struct ParcelNode));
	if (newNode == NULL) {
		printf("Failed to allocate memory for new node\n");
		exit(EXIT_FAILURE);
	}

	size_t length = strlen(destination);

	newNode->destination = (char*)malloc(length + 1); // +1 for null
	if (newNode->destination == NULL) {
		printf("Failed to allocate memory for destination\n");
		exit(EXIT_FAILURE);
	}

	snprintf(newNode->destination, length + 1, "%s", destination);

	newNode->weight = weight;
	newNode->value = value;

	newNode->left = NULL;
	newNode->right = NULL;

	return newNode;
}

/*
* FUNCTION					: insertParcel
* DESCRIPTION				:
*	This function inserts a new parcel into the BST
* PARAMETERS				:
*	struct ParcelNode* root	: The root node
*	char* destination		: The destination of the parcel
*	int weight				: The weight of the parcel in grams
*	float value				: The valuation of the parcel
* RETURNS					:
* 	struct ParcelNode*		: The newly created parcel node
*/
struct ParcelNode* insertParcel(struct ParcelNode* root, char* destination, int weight, float value) {
	if (root == NULL) {
		return createNewNode(destination, weight, value);
	}

	if (weight < root->weight) {
		root->left = insertParcel(root->left, destination, weight, value);
	}
	else if (weight > root->weight) {
		root->right = insertParcel(root->right, destination, weight, value);
	}

	return root;
}

/*
* FUNCTION		    : removeNewLine
* DESCRIPTION		:
*	Removes the first new line character from a string
* PARAMETERS		:
*	char* str		: The string to remove a new line from
* RETURNS		    :
* 	void 	    	: No return value
*/
void removeNewLine(char* str) {
	str[strcspn(str, "\n")] = '\0';
}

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
* FUNCTION					: printBST
* DESCRIPTION				:
*	A simple function to print everything in a binary search tree
* PARAMETERS				:
*	struct ParcelNode* root	: The root node to start from
* RETURNS					:
* 	void					: No return value
*/
void printBST(struct ParcelNode* root) {
	if (root == NULL) {
		return;
	}

	printf("Destination: %s, Weight (grams): %d, Value: $%.2f\n", root->destination, root->weight, root->value);

	printBST(root->left);
	printBST(root->right);
}

/*
* FUNCTION		    : displayParcelsByCountry
* DESCRIPTION		:
*	Displays all the parcels for a specific country
* PARAMETERS		:
*	None
* RETURNS		    :
* 	void			: No return value
*/
void displayParcelsByCountry(struct CountryHashTable* hashTable) {
	printf("Enter a country: ");

	char country[COUNTRY_MAX_LENGTH + 1] = { 0 };
	fgets(country, sizeof(country), stdin);

	removeNewLine(country);

	int hash = djb2Hash(country) % BUCKET_COUNT;
	struct ParcelNode* root = hashTable->buckets[hash];
	if (root == NULL) {
		printf("There are no parcels for this country\n");
	}
	else {
		printBST(root);
	}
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

	struct CountryHashTable* hashTable = initializeHashTable();

	char buffer[LINE_BUFFER_SIZE];
	while (fgets(buffer, sizeof(buffer), couriersFile) != NULL) {
		if (buffer[0] == '\n' || buffer[0] == '\0') {
			continue; // skip empty lines
		}

		// find the destination/country
		char* firstCommaPtr = strchr(buffer, ',');
		if (firstCommaPtr == NULL) {
			printf("Error: Couldn't find the first comma on this line\n");
			continue;
		}

		int destinationLength = (firstCommaPtr - buffer) + 1;

		char destinationStr[COUNTRY_MAX_LENGTH + 1] = { 0 };
		snprintf(destinationStr, destinationLength, "%s", buffer);

		// find the weight
		char* secondCommaPtr = strchr(firstCommaPtr + 1, ',');
		if (secondCommaPtr == NULL) {
			printf("Error: Couldn't find the second comma on this line\n");
			continue;
		}

		char* weightStartPos = firstCommaPtr + 1; // skip the comma by starting at + 1

		int weightLength = (secondCommaPtr - weightStartPos) + 1;

		char weightStr[WEIGHT_MAX_LENGTH + 1] = { 0 };
		snprintf(weightStr, weightLength, "%s", weightStartPos);

		int weight;
		if (!sscanf(weightStr, "%d", &weight)) {
			printf("Error: Failed to read weight as integer\n");
			continue;
		}

		// the remaining part is the value
		char* valueStartPos = secondCommaPtr + 1; // skip the comma again

		int valueLength = strlen(valueStartPos);

		char valueStr[VALUE_MAX_LENGTH + 1] = { 0 };
		snprintf(valueStr, valueLength, "%s", valueStartPos);

		float value;
		if (!sscanf(valueStr, "%f", &value)) {
			printf("Error: Failed to read value as float\n");
			continue;
		}

		// insert
		int hash = djb2Hash(destinationStr) % BUCKET_COUNT;
		hashTable->buckets[hash] = insertParcel(hashTable->buckets[hash], destinationStr, weight, value);
	}

	fclose(couriersFile); // we dont need the file anymore so we can close it here

	// user menu
	bool running = true;
	while (running) {
		printf("-------------------------------------------\n");
		printf("1. Get parcels by country\n");
		printf("2. Get parcels by country and filter with weight\n");
		printf("3. Get total parcel weight and value by country\n");
		printf("4. Get least and most expensive parcels by country\n");
		printf("5. Get lightest and heaviest parcels by country\n");
		printf("6. Exit\n");
		printf("-------------------------------------------\n");
		printf("Enter a number to choose an action: ");

		char menuInputBuffer[MENU_INPUT_BUFFER_SIZE] = { 0 };
		fgets(menuInputBuffer, sizeof(menuInputBuffer), stdin);

		// clean the input buffer if there is more in stdin
		if (strchr(menuInputBuffer, '\n') == NULL) {
			cleanInputBuffer();
		}

		removeNewLine(menuInputBuffer);

		if (strlen(menuInputBuffer) == 0) {
			printf("Error: You can only enter numbers from 1 to 6\n");
			continue;
		}

		int number;
		if (sscanf(menuInputBuffer, "%d", &number) == 0) {
			printf("Error: You can only enter numbers from 1 to 6\n");
			continue;
		}

		switch (number) {
			case 1:
				displayParcelsByCountry(hashTable);
				break;
			case 2:
			
				break;
			case 3:
			
				break;
			case 4:
			
				break;
			case 5:
			
				break;
			case 6:
				running = false;
				break;
			default:
				printf("Error: There is no operation for that number\n");
				break;
		}
	}

	return 0;
}