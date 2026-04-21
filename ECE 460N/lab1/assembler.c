/*
	Name 1: Akshay Santosh
	UTEID 1: as235628
*/


#include <stdio.h> /* standard input/output library */
#include <stdlib.h> /* Standard C Library */
#include <string.h> /* String operations library */
#include <ctype.h> /* Library for useful character operations */
#include <limits.h> /* Library for definitions of common variable type characteristics */
#include <stdint.h>


#define MAX_LEN 12    
#define MAX_SYMBOLS 255

typedef struct {
	int address;
	char text[MAX_LEN + 1];	/* Question for the reader: Why do we need to add 1? */
  //because you have a null terminator
} Symbol;

int symbolCount;
Symbol symbolTable[MAX_SYMBOLS];
int readLabel(char *label)
{
  for (int i = 0; i < symbolCount; i++)
  {
    if (strcmp(label, symbolTable[i].text) == 0)
      return symbolTable[i].address;
  }
  return -1;
}

void addLabel(char *label, int address)
{
  if (readLabel(label) != -1) 
  {
  printf("Duplicate label: %s\n", label);
  exit(4);
  }
  if (symbolCount >= MAX_SYMBOLS)
  {
    printf("Table full\n");
    exit(4);
  }
  
  strncpy(symbolTable[symbolCount].text, label, MAX_LEN);
  symbolTable[symbolCount].text[MAX_LEN] = '\0';
  symbolTable[symbolCount].address = address;
  symbolCount++;
  return;
}



int recOpcode(char* opcodestr)
{
  char *opcodes[] = 
  {
    "add","and","xor","not","br","brn","brz","brp","brnz","brnp","brzp","brnzp","lea","ldw","stw","ldb","stb","jsr","jsrr","jmp","ret","trap",
    "lshf","rshfl","rshfa",
    "nop","halt","rti"
  };

  int numOps = sizeof(opcodes) / sizeof(opcodes[0]);
  for (int i = 0; i < numOps; i++)
  {
    if (strcmp(opcodes[i], opcodestr) == 0)
      return i;
  }
  return -1; 
}

//String -> number
int stringToNum(char *convert) 
{
    char *t_ptr;
    char *temp = convert;
    long int numLong;
    int k, length;
    int num, neg = 0;
    

    if (*convert == '#') //decimal
    {                 
        convert++;

        if (*convert == '-') 
        { 
          neg = 1; 
          convert++; 
        }
        t_ptr = convert;
        length = (int)strlen(t_ptr);
        for (k = 0; k < length; k++) 
        {
            if (!isdigit((unsigned char)*t_ptr)) 
            {
                printf("Error: invalid decimal operand, %s\n", temp);
                exit(4);
            }
            t_ptr++;
        }
        num = atoi(convert);
        if (neg) num = -num;
        return num;
    } 
    else if (*convert == 'x') //hex
    {           
        convert++;
        if (*convert == '-')
        { 
        neg = 1;
        convert++; 
        }
        t_ptr = convert;

        length = (int)strlen(t_ptr);

        for (k = 0; k < length; k++) 
        {
            if (!isxdigit((unsigned char)*t_ptr)) 
            {
                printf("Error: invalid hex operand, %s\n", temp);
                exit(4);
            }
            t_ptr++;
        }
        numLong = strtol(convert, NULL, 16);
        num = (numLong > INT_MAX) ? INT_MAX : (int)numLong;
        if (neg) num = -num;
        return num;
    } 
    else 
    {
        printf("Error: invalid operand, %s\n", temp);
        exit(4);
    }
}



enum { 
  DONE, OK, EMPTY_LINE 
};

int goThrough(FILE *inpFile, char *lineRead,
  char **inpLabel, char **opp,
  char **inp1, char **inp2,
  char **inp3, char **inp4)
{
    char *lPtr;
    int i;

    if (!fgets(lineRead, MAX_SYMBOLS, inpFile)) //reached the end
        return DONE; 

    for (i = 0; i < strlen(lineRead); i++)
        lineRead[i] = tolower(lineRead[i]);

    *inpLabel = *opp = *inp1 = *inp2 = *inp3 = *inp4 = lineRead + strlen(lineRead);

    lPtr = lineRead;
    while (*lPtr != ';' && *lPtr != '\0' && *lPtr != '\n') //skip comments
        lPtr++;
    *lPtr = '\0';

    
    if (!(lPtr = strtok(lineRead, "\t\n ,")))
        return EMPTY_LINE; 

    if (recOpcode(lPtr) == -1 && lPtr[0] != '.') 
    {
        *inpLabel = lPtr;
        if (!(lPtr = strtok(NULL, "\t\n ,")))
            return OK; 
    }
    *opp = lPtr; //opcode

    if ((lPtr = strtok(NULL, "\t\n ,"))) 
    *inp1 = lPtr; //operands
    if ((lPtr = strtok(NULL, "\t\n ,"))) 
    *inp2 = lPtr;
    if ((lPtr = strtok(NULL, "\t\n ,"))) 
    *inp3 = lPtr;
    if ((lPtr = strtok(NULL, "\t\n ,"))) 
    *inp4 = lPtr;

    return OK;
}

int checkRegister(char *input)
{
  return input && input[0] == 'r' && input[1] >= '0' && input[1] <= '7' && input[2] == '\0';
}

int checkOffset(char *input)
{
  return input && (input[0] == '#' || input[0] == 'x');
}

int regnum(char *input)
{
  if(checkRegister(input))
    return (input[1] - '0'); 
  else
  {
    printf("Invalid register number");
    exit(4);
  }
}

int pcoffset(int dest, int PC)
{
  int delta = dest - PC;
  if (delta % 2 != 0)
  {
    printf("Invalid alignment");
    exit(4);
  }
  return (delta / 2); 
}

uint16_t gen_three_operand_instr(char* arg1, char* arg2, char* arg3, uint16_t opcode) 
{
    uint16_t word = 0;

    word |= (opcode & 0xF) << 12;           
    word |= (regnum(arg1) & 7) << 9;       
    word |= (regnum(arg2) & 7) << 6;       

    if (checkOffset(arg3)) 
    {                      
        int offset5 = stringToNum(arg3);
        if (offset5 < -16 || offset5 > 15) 
        {
            printf("offset5 out of range\n");
            exit(4);
        }
        word |= (1 << 5);                   
        word |= (offset5 & 0x1F);              
    } else                                 
        word |= (regnum(arg3) & 7);         

    return word;
}

uint16_t brfunc(char* spec, char* label, int PC)
{
  //0000 nzp offset9
  uint16_t word = 0; 
  uint16_t nzp = 0;
  char* condition = spec+2;
  if(*condition == '\0') //just BR
  { 
    nzp = 0x7;
  }
  else{
    for(int i = 0; condition[i] != '\0'; ++i)
    {
      switch(condition[i])
      {
        case 'n': nzp |= 0x4; break;
        case 'z': nzp |= 0x2; break;
        case 'p': nzp |= 0x1; break;
        default: printf("Invalid condition"); exit(4);
      }
    }
  }
  word |= nzp << 9; 
  int destination = readLabel(label);
  if (destination < 0){
    printf("Invalid label\n");
    exit(4);
  }

  int off9 = pcoffset(destination, PC);
  if (off9 < -256 || off9 > 255){
    printf("offset9 out of bounds\n");
    exit(4);
  }
  word |= (uint16_t) (off9 & 0x1FF); // add imm9 

  return word;
}

uint16_t jmpfunc(char* reg)
{
  uint16_t word = 0;
  if(checkRegister(reg) == 0){
    printf("Invalid register");
    exit(4);
  }
  
  word |= (0xC << 12); 
  word |= (regnum(reg) & 7) << 6; 
  return word;
}

uint16_t jsrfunc(char* destination, int PC)
{
  uint16_t word = 0;
  word |= (0x4 << 12);
  word |= 1 << 11;
  int off11;

 
  int address = readLabel(destination);
    if (address < 0){
      printf("Invalid label\n");
      exit(4);
    }
    off11 = pcoffset(address, PC);

  if (off11 < -1024 || off11 > 1023){
    printf("PC offset out of range\n");
    exit(4);
  }
  else{
    word |= (uint16_t) (off11 & 0x7FF);
  }

  return word;

}

uint16_t jsrrfunc(char* reg)
{
  uint16_t word = 0;
  if(checkRegister(reg) == 0){
    printf("Invalid register\n");
    exit(4);
  }
  word |= (0x4 << 12);
  word |= (regnum(reg) & 7) << 6;

  return word;
}

uint16_t gen_mem_instr(char* reg1, char* baseR, char* offset, uint16_t opcode, int isLoad) 
{
    // Check registers
    if (!checkRegister(baseR) || !checkRegister(reg1)) 
    {
        printf("Invalid registers\n");
        exit(4);
    }

    // Check offset
    if (!checkOffset(offset)) 
    {
        printf("Invalid offset\n");
        exit(4);
    }
    int off6 = stringToNum(offset);
    if (off6 < -32 || off6 > 31) 
    {
        printf("Offset out of bounds\n");
        exit(4);
    }

    uint16_t word = 0;
    word |= (opcode & 0xF) << 12;          
    if (isLoad) 
        word |= (regnum(reg1) & 7) << 9;   
    else 
        word |= (regnum(reg1) & 7) << 9;   
    word |= (regnum(baseR) & 7) << 6;      
    word |= (off6 & 0x3F);                 

    return word;
}


uint16_t leafunc(char* dr, char* destination, int PC)
{
  if (checkRegister(dr) == 0)
  {
    printf("Invalid register(s)\n");
    exit(4);
  }

  int off9;
  if (destination && (destination[0] == '#' || destination[0] == 'x')){
    off9 = stringToNum(destination);
  }
  else{
    int address = readLabel(destination);
    if (address < 0){
      printf("Invalid address\n");
      exit(4);
    }
    off9 = pcoffset(address, PC);
  }

  if(off9 < -256 || off9 > 255){
    printf("Offset out of range\n");
    exit(4);
  }

  uint16_t word = 0;
  word |= 0xE << 12;
  word |= (regnum(dr) & 7) << 9; // adds DR
  word |= (uint16_t) (off9 & 0x1FF); // add offset
  return word;
}

uint16_t notfunc(char* dr, char* sr)
{
  if (checkRegister(dr) == 0 || checkRegister(sr) == 0)
  {
    printf("Invalid register");
    exit(4);
  }
  uint16_t word = 0;
  word |= 0x9 << 12;
  word |= (regnum(dr) & 7) << 9;
  word |= (regnum(sr) & 7) << 6; 
  word |= 0x3F;
  return word;
}


uint16_t shiftfunc(char* dr, char* sr, char* shift, int right, int logic){
  if (checkRegister(dr) == 0 || checkRegister(sr) == 0){
    printf("Invalid register(s)\n");
    exit(4);
  }
  if (checkOffset(shift) == 0){
    printf("Invalid shift\n");
    exit(4);
  }

  int imm4 = stringToNum(shift);
  if(imm4 < 0 || imm4 > 15){
    printf("Immediate out of range");
    exit(4);
  }

  uint16_t word = 0;
  word |= 0xD << 12; 
  word |= (regnum(dr) & 7) << 9; 
  word |= (regnum(sr) & 7) << 6; 

  word |= (uint16_t)((logic & 1) << 5);
  word |= (uint16_t)((right & 1) << 4);
  word |= (uint16_t)(imm4 & 0xF);
  return word;
}

uint16_t trapfunc(char* trapvector)
{

  if(!trapvector || checkOffset(trapvector) == 0)
  {
    printf("Invalid trap vector");
    exit(4);
  }
  int trapinstr = stringToNum(trapvector);
  if (trapinstr < 0 || trapinstr > 255)
  {
    printf("Invalid TRAP instruction");
    exit(4);
  }
  
  if(!(trapvector && (trapvector[0]=='x' || trapvector[0]=='X')))
  { 
  printf("Invalid trap vector (must be hex)"); 
  exit(4); 
  }

  uint16_t word = 0;
  word |= 0xF << 12; // 1111
  word |= (uint16_t)(trapinstr & 0xFF);
  return word;

}

int main(int argc, char *argv[])
{

  if(argc != 3) 
  {
    printf("Invalid # of arguments\n");
    exit(4);;
  }

  FILE* infile = fopen(argv[1], "r");

  if (!infile)
  {
    printf("Error: Cannot open input file %s\n", argv[1]);
    exit(4);
  }

  FILE* outfile = fopen(argv[2], "w"); 

  if (!outfile) 
  {
    printf("Error: Cannot open output file %s\n", argv[2]);
    exit(4);
  }
  int isOrig = 0; int isEnd = 0; int ORIG = 0; int PC = 0;
  char lineRead[256]; char* inpLabel, *opp, *inp1, *inp2, *inp3, *inp4;

  while(1)
  {

    // go through input file
    int read = goThrough(infile, lineRead, &inpLabel, &opp, &inp1, &inp2, &inp3, &inp4);
    if (read == DONE) break;
    if (read == EMPTY_LINE) continue;

    if(!isOrig)
    {
      if(strcmp(opp, ".orig") == 0)
      {
        ORIG = stringToNum(inp1); 
        PC = ORIG;
        isOrig = 1;
      }
      else
      {
        printf("No .ORIG at start");
        fclose(infile);
        fclose(outfile);
        return 4;
      }
      continue;

    }
    if (strcmp(opp, ".end") == 0){
      isEnd = 1;
      break;
    }

    if (inpLabel && *inpLabel) 
    {
      if (!opp || *opp == '\0') 
      {
        printf("Error: label must be on the same line\n");
        fclose(infile); 
        fclose(outfile);
        exit(4);
      }
      addLabel(inpLabel, PC);
    }


    if (!strcmp(opp, ".fill")) 
    PC += 2;
    else if (opp[0] != '.') 
    PC += 2;
    
  }

  if (isEnd == 0 || isOrig == 0)
  {
    printf("Invalid ASM files");
    fclose(infile);
    fclose(outfile);
    return 4;
  }

  fclose(infile);
  infile = fopen(argv[1], "r");
  if(!infile) 
  { 
    printf("Error reading input file\n"); fclose(infile); 
    fclose(outfile); exit(4); 
  }

  fprintf(outfile, "0x%.4X\n", ORIG);
  isOrig = 0;
  PC = ORIG;

  while (1)
  { 
    int read = goThrough(infile, lineRead, &inpLabel, &opp, &inp1, &inp2, &inp3, &inp4);
    if (read == DONE)
    break; 
    if (read == EMPTY_LINE)
    continue; 

    if (!isOrig) 
    { 
      if (strcmp(opp, ".orig") == 0) 
      {
        isOrig = 1;
        continue;
      }
    }

    if (strcmp(opp, ".end") == 0)
      break;
    

    if (!opp || *opp == '\0') 
    {
      printf("Error: label must be on the same line\n");
      fclose(infile); 
      fclose(outfile);
      exit(4);
    }


    uint16_t word = 0;
    
    if (strcmp(opp, ".fill") == 0)
    {
      if (inp1 && (inp1[0] == 'x' || inp1[0] == '#'))
      word = (uint16_t) stringToNum(inp1);
      else 
      {
        int address = readLabel(inp1);
        if (address < 0)
        {
          printf("Invalid label");
          fclose(infile);
          fclose(outfile);
          exit(4);
        }
        word = (uint16_t) address;
      }
      // Separates the .fill case from normal instructions
      fprintf(outfile, "0x%04X\n", word);
      PC += 2;
      continue;
    }
    //Full LC3-b ISA
    if (strcmp(opp, "nop") == 0)
      word = 0x0000;
    else if (strcmp(opp, "halt") == 0)
      word = 0xF025;
    else if (strcmp(opp, "add") == 0)
      word = gen_three_operand_instr(inp1, inp2, inp3,0x1);
    else if (strcmp(opp, "and") == 0)
      word = gen_three_operand_instr(inp1, inp2, inp3, 0x5);
    else if (strncmp(opp, "br", 2) == 0)
      word = brfunc(opp, inp1, PC+2);
    else if (strcmp(opp, "jmp") == 0)
      word = jmpfunc(inp1);
    else if (strcmp(opp, "jsr") == 0)
      word = jsrfunc(inp1, PC+2);
    else if (strcmp(opp, "jsrr") == 0)
      word = jsrrfunc(inp1);
    else if (strcmp(opp, "ldb") == 0)
      word = gen_mem_instr(inp1, inp2, inp3, 0x2, 1);
    else if (strcmp(opp, "ldw") == 0)
      word = gen_mem_instr(inp1, inp2, inp3, 0x6, 1);
    else if (strcmp(opp, "lea") == 0)
      word = leafunc(inp1, inp2, PC+2);
    else if (strcmp(opp, "not") == 0)
      word = notfunc(inp1, inp2);
    else if (strcmp(opp, "ret") == 0)
      word = jmpfunc("r7");
    else if (strcmp(opp, "rti") == 0)
      word = 0x8 << 12;
    else if (strcmp(opp, "lshf") == 0)
      word = shiftfunc(inp1, inp2, inp3, 0, 0);
    else if (strcmp(opp, "rshfl") == 0)
      word = shiftfunc(inp1, inp2, inp3, 1, 0);
    else if (strcmp(opp, "rshfa") == 0)
      word = shiftfunc(inp1, inp2, inp3, 1, 1);
    else if (strcmp(opp, "stb") == 0)
      word = gen_mem_instr(inp1, inp2, inp3,0x3,0);
    else if (strcmp(opp, "stw") == 0)
      word = gen_mem_instr(inp1, inp2, inp3,0x7,0);
    else if (strcmp(opp, "trap") == 0)
      word = trapfunc(inp1);
    else if (strcmp(opp, "xor") == 0)
      word = gen_three_operand_instr(inp1, inp2, inp3, 0x9);
    else
    {
      printf("Unknown opcode: %s\n", opp);
      fclose(infile);
      fclose(outfile);
      exit(4);
    }

    fprintf(outfile, "0x%.4X\n", word);
    PC+=2;
  }
}