#include <stdio.h>
#include <string.h>

#define MAX_WORD_LEN 100

int edit_dist(char word1[], char word2[]);
int min(int a, int b);

int main() {

	char word1[MAX_WORD_LEN], word2[MAX_WORD_LEN];
	fgets(word1, MAX_WORD_LEN, stdin); //get the first word from the user
	word1[strlen(word1) - 1] = '\0';
	fgets(word2, MAX_WORD_LEN, stdin); //get the second word from the user
	word2[strlen(word2) - 1] = '\0';

	printf("%d\n", edit_dist(word1, word2));
	return (0);
}

int min(int a, int b) { //return the minimum of two integers
	if (a < b) {
		return (a);
	} else {
		return (b);
	}
}

int edit_dist(char word1[], char word2[]) {
	//we will use dynamic programming to solve this problem like in the tutorial
	//for saving space we will only keep two rows of the matrix at a time:
	//the one above the current row and the current row itself
	int word1_len = strlen(word1);
	int word2_len = strlen(word2);
	int row1[word2_len + 1];
	int row2[word2_len + 1];
	int *upper_row = row1;
	int *temp_row = row2;
	int *swap; //for the next iteretion we will need to store the cuttent row.

	for(int i = 0; i <= word2_len; i++) { //initialize the first row.
		upper_row[i] = i;
	}

	for(int i = 1; i <= word1_len; i++) {
		temp_row[0] = i;
		for(int j = 1; j <= word2_len; j++) {			
			if(word1[i - 1] == word2[j - 1]) {
				temp_row[j] = upper_row[j - 1];
			} else {
				temp_row[j] = 1 + min(upper_row[j - 1],
								  min(upper_row[j],
								  temp_row[j - 1]));
			}
		}
		swap = upper_row;
		upper_row = temp_row;
		temp_row = swap;
	}

	return (upper_row[strlen(word2)]);
}
