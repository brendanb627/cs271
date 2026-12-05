/****************************************
 * C-ploration 4 for CS 271
 *
 * [NAME] Brebdnandnasjnd
 * [TERM] FALL $YEAR$
 *
 ****************************************/
#include "parser.h"
#include "error.h"
#include "hack.h"
#include "symtable.h"

/* Function: strip
 * -------------
 * remove whitespace and comments from a line
 *
 * s: the char* string to strip
 *
 * returns: the stripped char* string
 */
char *strip(char *s)
{
	char s_new[strlen(s) + 1];
	s_new[0] = '\0';
	int i = 0;
	for (char *s2 = s; *s2; s2++)
	{
		if (*s2 == '/' && *(s2 + 1) == '/')
		{
			break;
		}
		else if (!isspace(*s2))
		{
			s_new[i++] = *s2;
		}
	}
	s_new[i] = '\0';
	strcpy(s, s_new);
	return s;
}

char *extract_label(const char *line, char *label)
{
	int j = 0;
	char label1[MAX_LABEL_LENGTH] = {0};
	for (int i = 1; i < (int)(strlen(line) - 1); i++)
	{
		label1[j] = line[i];
		j++;
	}
	strcpy(label, label1);
	return label;
}

/* Function: parse
 * -------------
 * iterate each line in the file and strip whitespace and comments.
 *
 * file: pointer to FILE to parse
 *
 * returns: nothing
 */
int parse(FILE *file, instruction *instructions)
{
	char line[MAX_LINE_LENGTH] = {0};
	hack_addr addr = 0;
	unsigned int line_num = 0;
	unsigned int instr_num = 0;
	instruction instr;
	add_predefined_symbols();

	while (fgets(line, sizeof(line), file))
	{
		line_num++;
		strip(line);
		if (*line == '\0')
			continue;

		if (is_Atype(line))
		{
			if (!parse_A_instruction(line, &instr.instr.a))
			{
				exit_program(EXIT_INVALID_A_INSTR, line_num, line);
			}
			instr.type = ATYPE;
			addr++;
		}
		else if (is_label(line))
		{
			extract_label(line, line);
			if (!isalpha(line[0]))
			{
				exit_program(EXIT_INVALID_LABEL, line_num, line);
			}
			if (symtable_find(line) != NULL)
			{
				exit_program(EXIT_SYMBOL_ALREADY_EXISTS, line_num, line);
			}
			symtable_insert(line, addr);
			continue;
		}
		else if (is_Ctype(line))
		{
			char tmp_line[MAX_LINE_LENGTH] = {0};
			strcpy(tmp_line, line);
			parse_C_instruction(tmp_line, &instr.instr.c);

			if (instr.instr.c.dest == DEST_INVALID)
			{
				exit_program(EXIT_INVALID_C_DEST, line_num, line);
			}
			if (instr.instr.c.comp == COMP_INVALID)
			{
				exit_program(EXIT_INVALID_C_COMP, line_num, line);
			}
			if (instr.instr.c.jump == JMP_INVALID)
			{
				exit_program(EXIT_INVALID_C_JUMP, line_num, line);
			}
			instr.type = CTYPE;
			addr++;
		}

		if (instr_num >= MAX_INSTRUCTIONS)
		{
			exit_program(EXIT_TOO_MANY_INSTRUCTIONS, MAX_INSTRUCTIONS + 1);
		}
		instructions[instr_num] = instr;
		instr_num++;
	}
	return instr_num;
}

bool is_Atype(const char *line)
{
	return line[0] == '@';
}

bool is_label(const char *line)
{
	return line[0] == '(' && line[strlen(line) - 1] == ')';
}

bool is_Ctype(const char *line)
{
	return !(is_label(line) || is_Atype(line));
}

void add_predefined_symbols()
{
	for (int i = 0; i < NUM_PREDEFINED_SYMBOLS; i++)
	{
		symtable_insert(predefined_symbols[i].name, predefined_symbols[i].address);
	}
}

bool parse_A_instruction(const char *line, a_instruction *instr)
{
	char *s = malloc(strlen(line));
	strcpy(s, line + 1);
	char *s_end = NULL;
	long result = strtol(s, &s_end, 10);
	if (s == s_end)
	{
		instr->operand.label = malloc(strlen(line));
		strcpy(instr->operand.label, s);
		instr->is_addr = false;
	}
	else if (*s_end != '\0')
	{
		free(s);
		return false;
	}
	else
	{
		instr->operand.address = result;
		instr->is_addr = true;
	}

	free(s);
	return true;
}

void parse_C_instruction(char *line, c_instruction *instr)
{
	char *dest = NULL;
	char *comp = NULL;
	char *jump = NULL;
	int a = 0;

	char *token = strtok(line, ";");
	jump = strtok(NULL, ";");

	dest = strtok(token, "=");
	comp = strtok(NULL, "=");
	if (comp == NULL)
	{
		comp = dest;
		dest = NULL;
	}

	instr->jump = str_to_jumpid(jump);
	instr->comp = str_to_compid(comp, &a);
	instr->dest = str_to_destid(dest);
	instr->a = a;

}

opcode instruction_to_opcode(c_instruction instr)
{
	opcode op = 0;
	op |= (7 << 13);
	op |= (instr.a    << 12);
	op |= (instr.comp << 6);
	op |= (instr.dest << 3);
	op |= (instr.jump << 0);
	return op;
}

void assemble(const char * file_name, instruction* instructions, int num_instructions) {
	
	char hack_name[strlen(file_name) + strlen(".hack") + 1];
	strcpy(hack_name, file_name);
	strcat(hack_name, ".hack");
	FILE *fout = fopen(hack_name, "w");
	if (fout == NULL) {
		exit_program(EXIT_CANNOT_OPEN_FILE, hack_name);
	}
	int next_add = 16;   

	for (int i = 0; i < num_instructions; i++)
	{
		instruction instr = instructions[i];
		opcode op = 0;
		if (instr.type == ATYPE)
		{
			if (instr.instr.a.is_addr)
			{
				op = instr.instr.a.operand.address;
			}
			else
			{
				char *label = instr.instr.a.operand.label;
				Symbol *sym = symtable_find(label);
				if (sym == NULL)
				{
					symtable_insert(label, next_add);
					op = next_add;
					next_add++;
				}
				else
				{
					op = sym->address;
				}
				free(label);
			}
		}
		else if (instr.type == CTYPE)
		{
			op = instruction_to_opcode(instr.instr.c);
		}
		fprintf(fout, "%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c\n", OPCODE_TO_BINARY(op));
	}
	fclose(fout);
}