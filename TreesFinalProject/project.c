/*
* FILE			    : project.c
* PROJECT	        : Group Project - Managing Products with Trees
* PROGRAMMER		: Justin Li
* FIRST VERSION		: 12/15/2026
* DESCRIPTION		:
*	This file contains the code for the program's entire functionality
*/

// Github: https://github.com/j3534/A04_DS

// couriers.txt is a text file containing 2500 lines of destination,weight,value data
// it is located in the same directory as the source file so that it can be easily found from the relative path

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

#define NUMBER_INPUT_BUFFER_SIZE 4 // for buffers where we expect single numbers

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
* 	struct ParcelNode*		: The root node or the newly inserted parcel node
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
* FUNCTION					: freeBST
* DESCRIPTION				:
*	A function that goes through an entire bst and frees all parcel data
* PARAMETERS				:
*	struct ParcelNode* root	: The root node to start from
* RETURNS					:
* 	void					: No return value
*/
void freeBST(struct ParcelNode* root) {
	if (root == NULL) {
		return;
	}

	freeBST(root->left);
	freeBST(root->right);

	free(root->destination);
	free(root);
}

/*
* FUNCTION					: printBST
* DESCRIPTION				:
*	A simple function to print every parcel
* PARAMETERS				:
*	struct ParcelNode* root	: The root node to start from
* RETURNS					:
* 	void					: No return value
*/
void printBST(struct ParcelNode* root) {
	if (root == NULL) {
		return;
	}

	printBST(root->left);
	printf("Destination: %s, Weight (grams): %d, Value: $%.2f\n", root->destination, root->weight, root->value); // in order traversal
	printBST(root->right);
}

/*
* FUNCTION					: printWeightFilteredBST
* DESCRIPTION				:
*	A simple function to print every parcel, filtered by being more than or less than a certain weight
* PARAMETERS				:
*	struct ParcelNode* root	: The root node to start from
*	int weight				: The weight to filter by
*	int greater				: The direction, if 1: will only show weights greater or equal, if 0: will only show weights less than or equal
* RETURNS					:
* 	void					: No return value
*/
void printWeightFilteredBST(struct ParcelNode* root, int weight, int greater) {
	if (root == NULL) {
		return;
	}

	if (greater == 1) {
		if (root->weight < weight) { // if greater, then dont show weights less
			// if the weight is less, then the entire left side is too small, but the right side could still be larger
			printWeightFilteredBST(root->right, weight, greater);
			return;
		}
	}
	else if (greater == 0) {
		if (root->weight > weight) { // if not greater, dont show weights that are greater
			// if the weight is more, then the entire right side is too big, but the left side could still be smaller
			printWeightFilteredBST(root->left, weight, greater);
			return;
		}
	}

	printWeightFilteredBST(root->left, weight, greater);
	printf("Destination: %s, Weight (grams): %d, Value: $%.2f\n", root->destination, root->weight, root->value); // in order traversal
	printWeightFilteredBST(root->right, weight, greater);
}

/*
* FUNCTION					: sumParcelInfo
* DESCRIPTION				:
*	A simple function to add up the weight and value of every parcel
* PARAMETERS				:
*	struct ParcelNode* root	: The root node to start from
*	int* weight				: A pointer to a weight variable
*	float* value			: A pointer to a value variable
* RETURNS					:
* 	void					: No return value
*/
void sumParcelInfo(struct ParcelNode* root, int* weight, float* value) {
	if (root == NULL) {
		return;
	}

	*weight += root->weight;
	*value += root->value;

	sumParcelInfo(root->left, weight, value);
	sumParcelInfo(root->right, weight, value);
}

/*
* FUNCTION								: findCheapestAndMostExpensiveParcels
* DESCRIPTION							:
*	A simple function to find the cheapest and most expensive parcels
* PARAMETERS							:
*	struct ParcelNode* root				: The root node to start from
*	struct ParcelNode** cheapest		: A pointer to a variable for holding the cheapest node
*	struct ParcelNode** mostExpensive	: A pointer to a variable for holding the most expensive node
* RETURNS								:
* 	void								: No return value
*/
void findCheapestAndMostExpensiveParcels(struct ParcelNode* root, struct ParcelNode** cheapest, struct ParcelNode** mostExpensive) {
	if (root == NULL) {
		return;
	}

	if (*cheapest == NULL) {
		*cheapest = root;
	}
	else {
		if (root->value < (*cheapest)->value) {
			*cheapest = root; // only set the cheapest equal to the root if the current value is lower than the current cheapest
		}
	}
	if (*mostExpensive == NULL) {
		*mostExpensive = root;
	}
	else {
		if (root->value > (*mostExpensive)->value) {
			*mostExpensive = root; // only set the most expensive equal to the root if the current value is higher than the current most expensive
		}
	}

	findCheapestAndMostExpensiveParcels(root->left, cheapest, mostExpensive);
	findCheapestAndMostExpensiveParcels(root->right, cheapest, mostExpensive);
}

/*
* FUNCTION								: findLightestAndHeaviestParcels
* DESCRIPTION							:
*	A simple function to find the lightest and heaviest parcels
* PARAMETERS							:
*	struct ParcelNode* root				: The root node to start from
*	struct ParcelNode** lightest		: A pointer to a variable for holding the lightest node
*	struct ParcelNode** heaviest		: A pointer to a variable for holding the heaviest node
* RETURNS								:
* 	void								: No return value
*/
void findLightestAndHeaviestParcels(struct ParcelNode* root, struct ParcelNode** lightest, struct ParcelNode** heaviest) {
	if (root == NULL) {
		return;
	}

	if (*lightest == NULL) {
		*lightest = root;
	}
	else {
		if (root->weight < (*lightest)->weight) {
			*lightest = root; // only set the lightest equal to the root if the current value is lighter than the current cheapest
		}
	}
	if (*heaviest == NULL) {
		*heaviest = root;
	}
	else {
		if (root->weight > (*heaviest)->weight) {
			*heaviest = root; // only set the heaviest equal to the root if the current value is heavier than the current most expensive
		}
	}

	findLightestAndHeaviestParcels(root->left, lightest, heaviest);
	findLightestAndHeaviestParcels(root->right, lightest, heaviest);
}

/*
* FUNCTION								: displayParcelsByCountry
* DESCRIPTION							:
*	Displays all the parcels for a specific country
* PARAMETERS							:
*	struct CountryHashTable* hashTable	: The hash table to find the country in 
* RETURNS								:
* 	void								: No return value
*/
void displayParcelsByCountry(struct CountryHashTable* hashTable) {
	printf("Enter a country: ");

	char country[COUNTRY_MAX_LENGTH + 2] = { 0 };  // +2 for \0 & \n, i assume the user will not enter more than 20 characters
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
* FUNCTION								: displayParcelsByCountryAndWeight
* DESCRIPTION							:
*	Displays all the parcels for a specific country, filtered by the parcel's weight
* PARAMETERS							:
*	struct CountryHashTable* hashTable	: The hash table to find the country in 
* RETURNS								:
* 	void								: No return value
*/
void displayParcelsByCountryAndWeight(struct CountryHashTable* hashTable) {
	printf("Enter a country: ");

	char country[COUNTRY_MAX_LENGTH + 2] = { 0 }; // +2 for \0 & \n, i assume the user will not enter more than 20 characters
	fgets(country, sizeof(country), stdin);

	removeNewLine(country);

	printf("Enter a weight: ");

	char weightStr[WEIGHT_MAX_LENGTH + 2] = { 0 }; // +2 for \0 & \n, i assume the user will not enter more than 50000 (5 characters)
	fgets(weightStr, sizeof(weightStr), stdin);

	removeNewLine(weightStr);

	int weight;
	if (!sscanf(weightStr, "%d", &weight)) {
		printf("Error: Failed to read the target weight\n");
		return;
	}

	printf("Enter 1 to show parcels with greater weight, 0 to show parcels with less weight: ");

	char greaterStr[NUMBER_INPUT_BUFFER_SIZE + 2] = { 0 }; // +2 for \0 & \n
	fgets(greaterStr, sizeof(greaterStr), stdin);

	removeNewLine(greaterStr);

	int greater;
	if (!sscanf(greaterStr, "%d", &greater)) {
		printf("Error: Failed to read the weight filter\n");
		return;
	}

	if (greater != 1 && greater != 0) {
		printf("You did not specify a valid number (1 or 0) for how to filter by weight");
		return;
	}

	int hash = djb2Hash(country) % BUCKET_COUNT;
	struct ParcelNode* root = hashTable->buckets[hash];
	if (root == NULL) {
		printf("There are no parcels for this country\n");
	}
	else {
		printWeightFilteredBST(root, weight, greater);
	}
}

/*
* FUNCTION								: displayTotalValueAndWeightByCountry
* DESCRIPTION							:
*	Displays the total value and weight of all parcels combined for a specific country
* PARAMETERS							:
*	struct CountryHashTable* hashTable	: The hash table to find the country in 
* RETURNS								:
* 	void								: No return value
*/
void displayTotalValueAndWeightByCountry(struct CountryHashTable* hashTable) {
	printf("Enter a country: ");

	char country[COUNTRY_MAX_LENGTH + 2] = { 0 }; // +2 for \0 & \n, i assume the user will not enter more than 20 characters
	fgets(country, sizeof(country), stdin);

	removeNewLine(country);

	int hash = djb2Hash(country) % BUCKET_COUNT;
	struct ParcelNode* root = hashTable->buckets[hash];
	if (root == NULL) {
		printf("There are no parcels for this country\n");
	}
	else {
		int weightSum = 0;
		float valueSum = 0.0f;
		sumParcelInfo(root, &weightSum, &valueSum);

		printf("Total Parcel Weight: %d, Total Parcel Value: %.2f\n", weightSum, valueSum);
	}
}

/*
* FUNCTION								: displayCheapestAndMostExpensiveParcelsByCountry
* DESCRIPTION							:
*	Displays the highest value parcel and lowest value parcel for a specific country
* PARAMETERS							:
*	struct CountryHashTable* hashTable	: The hash table to find the country in 
* RETURNS								:
* 	void								: No return value
*/
void displayCheapestAndMostExpensiveParcelsByCountry(struct CountryHashTable* hashTable) {
	printf("Enter a country: ");

	char country[COUNTRY_MAX_LENGTH + 2] = { 0 }; // +2 for \0 & \n, i assume the user will not enter more than 20 characters
	fgets(country, sizeof(country), stdin);

	removeNewLine(country);

	int hash = djb2Hash(country) % BUCKET_COUNT;
	struct ParcelNode* root = hashTable->buckets[hash];
	if (root == NULL) {
		printf("There are no parcels for this country\n");
	}
	else {
		struct ParcelNode* cheapestParcel = NULL;
		struct ParcelNode* mostExpensiveParcel = NULL;

		findCheapestAndMostExpensiveParcels(root, &cheapestParcel, &mostExpensiveParcel);

		printf("Cheapest Parcel - Weight: %d, Value: $%.2f\n", cheapestParcel->weight, cheapestParcel->value);
		printf("Most Expensive Parcel - Weight: %d, Value: $%.2f\n", mostExpensiveParcel->weight, mostExpensiveParcel->value);
	}
}

/*
* FUNCTION								: displayLightestAndHeaviestParcelsByCountry
* DESCRIPTION							:
*	Displays the heaviest parcel and lightest parcel for a specific country
* PARAMETERS							:
*	struct CountryHashTable* hashTable	: The hash table to find the country in
* RETURNS								:
* 	void								: No return value
*/
void displayLightestAndHeaviestParcelsByCountry(struct CountryHashTable* hashTable) {
	printf("Enter a country: ");

	char country[COUNTRY_MAX_LENGTH + 2] = { 0 }; // +2 for \0 & \n, i assume the user will not enter more than 20 characters
	fgets(country, sizeof(country), stdin);

	removeNewLine(country);

	int hash = djb2Hash(country) % BUCKET_COUNT;
	struct ParcelNode* root = hashTable->buckets[hash];
	if (root == NULL) {
		printf("There are no parcels for this country\n");
	}
	else {
		struct ParcelNode* lightestParcel = NULL;
		struct ParcelNode* heaviestParcel = NULL;

		findLightestAndHeaviestParcels(root, &lightestParcel, &heaviestParcel);

		printf("Lightest Parcel - Weight: %d, Value: $%.2f\n", lightestParcel->weight, lightestParcel->value);
		printf("Heaviest Parcel - Weight: %d, Value: $%.2f\n", heaviestParcel->weight, heaviestParcel->value);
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

		size_t valueLength = strlen(valueStartPos);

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

		char menuInputBuffer[NUMBER_INPUT_BUFFER_SIZE] = { 0 };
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
				displayParcelsByCountryAndWeight(hashTable);
				break;
			case 3:
				displayTotalValueAndWeightByCountry(hashTable);
				break;
			case 4:
				displayCheapestAndMostExpensiveParcelsByCountry(hashTable);
				break;
			case 5:
				displayLightestAndHeaviestParcelsByCountry(hashTable);
				break;
			case 6:
				running = false;
				break;
			default:
				printf("Error: There is no operation for that number\n");
				break;
		}
	}

	// free everything
	for (int i = 0; i < BUCKET_COUNT; i++) {
		freeBST(hashTable->buckets[i]);
	}
	free(hashTable);

	return 0;
}