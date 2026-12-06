/****************************************
 * C-ploration 4 for CS 271
 * 
 * [NAME] Brendan Bessman
 * [TERM] FALL 2027
 * 
 ****************************************/
#include "parser.h"
#include "error.h"
#include "symtable.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdint.h>
 
#define MAX_LINE_LENGTH 200

int main(int argc, const char *argv[])
{
    if (argc != 2) {
        exit_program(EXIT_INCORRECT_ARGUMENTS, argv[0]);
    }

    FILE *fin = fopen(argv[1], "r");
    if (fin == NULL) {
        exit_program(EXIT_CANNOT_OPEN_FILE, argv[1]);
    }

	instruction *instructions = malloc(MAX_INSTRUCTIONS * sizeof(instruction));
	int num_instructions = parse(fin, instructions);
	fclose(fin);

	assemble(argv[1], instructions, num_instructions);

	free(instructions);
	return 0;
}

