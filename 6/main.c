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
	FILE *fin = fopen( argv[1], "r" );
	if (fin == NULL) {
		exit_program(EXIT_CANNOT_OPEN_FILE, argv[1]);
	}
	char out_file[100];
	strcpy(out_file, argv[1]);
	strcat(out_file, ".echo");
	FILE *fout = fopen( out_file, "w+" );
	
	parse(fin);
	fclose(fin);
	fclose(fout);
	assemble(argv[1], instructions, num_instructions);
	
	return 0;		
}

