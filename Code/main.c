// Need this to use the getline C function on Linux. Works without this on MacOs. Not tested on Windows.
#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>

#include "token.h"
#include "queue.h"
#include "stack.h"


/** 
 * Utilities function to print the token queues
 */
void print_token(const void* e, void* user_param);
void print_queue(FILE* f, Queue* q);

/** 
 * Function to be written by students
 */
void computeExpressions(FILE* input) {
	char *line=NULL;
	size_t len=0;
	int nb_caracteres_lus=0;
	while((nb_caracteres_lus=getline(&line,&len,input))!=-1){
		printf("Input :  %s",line);
	}
	if(EOF){
		perror("END OF FILE ");
	}
	perror("getline");
	free(line);
}

bool Symbol(char c){
	if(c==('+')|| c==('-') || c==('*') || c==('^') || c==('/') || c==('(') || c==(')')){
		return true;
	}
	return false;
}

Queue* stringToTokenQueue(const char* expression) {

	Queue *queue=create_queue();
	const char* curpos = expression;
	int nb_caracteres_numeriques=0;
	int i=0;
	while(curpos!='\0'){
		if((curpos!=' ')|| (curpos!='\n')){
			if(Symbol(expression[i])){
				i++;
			}
			nb_caracteres_numeriques++;
		}
	}
	Token *token=create_token_from_string(&expression,nb_caracteres_numeriques);
	queue=queue_push(queue,token);
	free(queue);
	free(token);

}

/** Main function for testing.
 * The main function expects one parameter that is the file where expressions to translate are
 * to be read.
 *
 * This file must contain a valid expression on each line
 *
 */
int main(int argc, char** argv){
	if (argc<2) {
		fprintf(stderr,"usage : %s filename\n", argv[0]);
		return 1;
	}
	
	FILE* input = fopen(argv[1], "r");

	if ( !input ) {
		perror(argv[1]);
		return 1;
	}

	computeExpressions(input);

	fclose(input);
	return 0;
}
 
void print_token(const void* e, void* user_param) {
	FILE* f = (FILE*)user_param;
	Token* t = (Token*)e;
	token_dump(f, t);
}

void print_queue(FILE* f, Queue* q) {
	fprintf(f, "(%d) --  ", queue_size(q));
	queue_map(q, print_token, f);
}