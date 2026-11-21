/****************************************
 * C-ploration 4 for CS 271
 * 
 * [NAME] Brebdnandnasjnd
 * [TERM] FALL $YEAR$
 * 
 ****************************************/
#include "parser.h"

/* Function: strip
 * -------------
 * remove whitespace and comments from a line
 *
 * s: the char* string to strip
 *
 * returns: the stripped char* string
 */
char *strip(char *s) {
	char s_new[strlen(s) + 1];
	s_new[0] = '\0';
	int i = 0;
	for (char *s2 = s; *s2; s2++) { 
		if (*s2 == '/' && *(s2+1) == '/') {
			break;
		}
		else if (!isspace(*s2)) {
			s_new[i++] = *s2;
		}
	}
	s_new[i] = '\0';
	strcpy(s, s_new);
	return s;
}

char *extract_label(const char *line, char* label) {
	int j = 0;
	char label1[MAX_LABEL_LENGTH] = {0};
	for (int i = 1; i<(int)(strlen(line)-1); i++) {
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
void parse(FILE * file){
	
	char line[MAX_LINE_LENGTH] = {0};
	hack_addr addr = 0;
	while (fgets(line, sizeof(line), file)) {
		strip(line);
		if (*line == '\0')
			continue;
		char inst_type = 'N';
		if (is_Atype(line)) {
			inst_type = 'A';
			addr++;
		}
		else if (is_label(line)) {
			inst_type = 'L';
			extract_label(line, line);
			symtable_insert(line, addr);
		}
		else if (is_Ctype(line)) {
			inst_type = 'C';
			addr++;
		}
		
		// printf("%c  %s\n", inst_type, line);
	}
}

bool is_Atype(const char *line) {
	return line[0] == '@';
}

bool is_label(const char *line) {
	return line[0] == '(' && line[strlen(line) - 1] == ')';
}

bool is_Ctype(const char *line) {
	return !(is_label(line) || is_Atype(line));
}