#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Symbols{
  char symb;
  char name[10];
}Symbols;

void showTokens(char **tokens, size_t size){
  printf("{");
  for(int i=0;i<size;i++){
    printf("%s, ", tokens[i]);
  }
  printf("}\n");
}

const char* looksymb(Symbols *symbols, int symSize, char code){
  for(int i=0;i<symSize;i++){
    if(symbols[i].symb == code){
      return symbols[i].name;
    }
  }

  return 0;
}

int isSymbol(const Symbols *symbols, const int symSize, const char code){
  for(int i=0;i<symSize;i++){
    if(symbols[i].symb == code){
      //printf("found %s", symbols[i].name);
      return 1;
    }
  }

  return 0;
}

char **newToken(char **tokens, size_t *size, const char *token){
  char **temp = realloc(tokens, (*size+1)*sizeof(char*));

  if(!temp){
    printf("memory allocation faild");
    return tokens;
  }
  tokens = temp;

  // copy new string into an array
  tokens[*size] = strdup(token);
  (*size)++;

  return tokens;
}

// free memory
void freeMem(char **tokens, size_t *size){
  for(int i=0;i<*size;i++){
    free(tokens[i]);
  }
  free(tokens);
}

int main(){
  char code[] = "str person.name = \"this is.string\";";
  
  char token[1000];
  char **tokens = NULL; // array of all tokens
  size_t tokenscount = 0; // current size of tokens
  size_t len = 0; // current lenght of data
  
  bool foundSTR = false; // if found string
  
  int symbSize = 21;
  Symbols symbols[21] = {
    {';', "<COL>"},
    {'.', "<DOT>"},
    {',', "<COM>"},
    {'+', "<ADD>"},
    {'-', "<SUB>"},
    {'*', "<MUL>"},
    {'/', "<DIV>"},
    {'=', "<EQL>"},
    {'(', "<LPR>"},
    {')', "<RPR>"},
    {'\'', "<SQT>"},
    {'\"', "<DQT>"},
    {'<', "<LAR>"},
    {'>', "<RAR>"},
    {'%', "<MOD>"},
    {'#', "<HAS>"},
    {'$', "<DOL>"},
    {'[', "<LSB>"},
    {']', "<RSB>"},
    {'{', "<LCB>"},
    {'}', "<RCB>"}
  };


  token[0] = '\0';
  // loop until end of text
  for(int i=0;code[i] != '\0'; i++){
    if(code[i] == ' ' & !foundSTR){ // check for space, only if foundSTR is false
      if(strlen(token) > 0){
        tokens = newToken(tokens, &tokenscount, token);
      }

      token[0] = '\0'; // reset token
    } else if(code[i] == '\"' & foundSTR){
      foundSTR = false;
      if(strlen(token) > 0){
        tokens = newToken(tokens, &tokenscount, token);
      }
      tokens = newToken(tokens, &tokenscount, "<DQT>");
      token[0] = '\0';
    } else if(isSymbol(symbols, symbSize, code[i]) & !foundSTR){
      
      // check for string
      if(code[i] == '\"'){
        if(!foundSTR){
          foundSTR = true;
        }
      }

      if(strlen(token) > 0){
        tokens = newToken(tokens, &tokenscount, token);
      }

      char getSym[100];
      strcpy(getSym, looksymb(symbols, symbSize, code[i]));
      // compare the quote if found a string, ignore checking symbols and spaces
      tokens = newToken(tokens, &tokenscount, getSym);

      token[0] = '\0';
    } else {
      size_t newlen = strlen(token);
      token[newlen] = code[i];
      token[newlen+1] = '\0';
    }
  }
  
  printf("size of tokens: %ld\n", tokenscount);
  showTokens(tokens, tokenscount);

  // free all tokens
  freeMem(tokens, &tokenscount);
  return 0;
}
