#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <string.h>


// SIGIL - Somewhat Intelligent General-purpose Interface Layer


// uses a pointer to a string
char* normalise(char str[]) {
	// malloc reserves memory by quantity
	char *new = malloc(strlen(str) + 1); 
	
	size_t j = 0;
	for (int i = 0; i < strlen(str); i++) {
		if (str[i] != ' ') {
			new[j++] = str[i];
		}
	}

	return new;
}

int min(int a, int b) {
	return a < b ? a : b;
}

char *rank(char phrase[], char *cmds[], size_t n_cmds) {
	// loop through all commands and rank
	int best = INT_MAX;
	char *best_string = "";
	int score = 0;
	int phrase_l = strlen(phrase);

	for (int i = 0; i < n_cmds; i ++) {
		
		int cmd_l = strlen(cmds[i]);

		int matrix[cmd_l + 1][phrase_l + 1];

		// fill edges
		for (int y = 0; y < cmd_l + 1; y++) {
			matrix[y][0] = y;
		}
		for (int x = 0; x < phrase_l + 1; x++) {
			matrix[0][x] = x;
		}

		// fill middle
		for (int j = 1; j < cmd_l + 1; j++) {
			for (int k = 1; k < phrase_l + 1; k++) {
				int is_same = 0;
				if (phrase[k] != cmds[i][j]) is_same = 1;

				int above = matrix[j - 1][k] + 1;
				int left = matrix[j][k - 1] + 1;
				int diag = matrix[j - 1][k - 1] + is_same;
				matrix[j][k] =  min(min(above, left), diag);
			}
		}
		best = min(best, matrix[cmd_l][phrase_l]);
		if (best == matrix[cmd_l][phrase_l]) best_string = cmds[i];

	}
	return best_string;
}



int main() {

	char *cmds[] = {"power off", "on", "power on", "boot", "reboot"};
	char str[100] = "off";


	char *winner = rank(normalise(str), cmds, 5);
	
	printf("%s\n", winner); 

}
