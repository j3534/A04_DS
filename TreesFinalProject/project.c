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

#define COUNTRY_MAX_LENGTH 20
#define WEIGHT_MAX_LENGTH 5
#define VALUE_MAX_LENGTH 7 // 4 + . and 2 decimal places

// we can assume the country will not be over 20 chars, 
// the maximum number of chars we can have in one line is: 20 + 1 + 5 + 1 + 7
// because the max we can have is (20 character name,50000,2000.00)
// so we will allocate 31 + 5 to be safe (and include \0, \r, \n)
#define LINE_BUFFER_SIZE 36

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
		sscanf(weightStr, "%d", &weight);

		// the remaining part is the value
		char* valueStartPos = secondCommaPtr + 1; // skip the comma again

		int valueLength = strlen(valueStartPos);

		char valueStr[VALUE_MAX_LENGTH + 1] = { 0 };
		snprintf(valueStr, valueLength, "%s", valueStartPos);

		float value;
		sscanf(valueStr, "%f", &value);

		// insert
		int hash = djb2Hash(destinationStr) % BUCKET_COUNT;
		hashTable->buckets[hash] = insertParcel(hashTable->buckets[hash], destinationStr, weight, value);
	}

	

	fclose(couriersFile);

	return 0;
}