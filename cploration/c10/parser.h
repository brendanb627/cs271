#ifndef __PARSER_H__
#define __PARSER_H__

/****************************************
 * C-ploration 4 for CS 271
 * 
 * [NAME] Brendan Bessman
 * [TERM] FALL 2027
 * 
 ****************************************/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>

#define MAX_HACK_ADDRESS INT16_MAX
#define MAX_INSTRUCTIONS MAX_HACK_ADDRESS
#define MAX_LINE_LENGTH  200
#define MAX_LABEL_LENGTH  (MAX_LINE_LENGTH - 2)

typedef int16_t hack_addr;
typedef int16_t opcode;

typedef struct a_instruction {
	union {
		hack_addr address;
		char *label;
	} operand;
	bool is_addr;
} a_instruction;

typedef struct c_instruction {
   unsigned int a:1;
   int comp;
   int dest;
   int jump;
} c_instruction;

enum instr_type {
   INVALID = -1,
   CTYPE,
   ATYPE
};

typedef struct instruction {
    enum instr_type type;
    union {
        a_instruction a;
        c_instruction c;
    } instr;
} instruction;

/** function prototypes **/
char *strip(char *s);

char *extract_label(const char *line, char* label);

bool is_Atype(const char *);
bool is_label(const char *);
bool is_Ctype(const char *);

int parse(FILE * file, instruction *instructions);

void add_predefined_symbols();

bool parse_A_instruction(const char *line, a_instruction *instr);

void parse_C_instruction(char *line, c_instruction *instr);

void assemble(const char * file_name, instruction* instructions, int num_instructions);
#endif
