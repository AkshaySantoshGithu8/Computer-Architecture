/*
    Name 1: Akshay Santosh
    UTEID 1: as235628
*/

/***************************************************************/
/*                                                             */
/*   LC-3b Instruction Level Simulator                         */
/*                                                             */
/*   EE 460N                                                   */
/*   The University of Texas at Austin                         */
/*                                                             */
/***************************************************************/

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/***************************************************************/
/*                                                             */
/* Files: isaprogram   LC-3b machine language program file     */
/*                                                             */
/***************************************************************/

/***************************************************************/
/* These are the functions you'll have to write.               */
/***************************************************************/

void process_instruction();

/***************************************************************/
/* A couple of useful definitions.                             */
/***************************************************************/
#define FALSE 0
#define TRUE  1

/***************************************************************/
/* Use this to avoid overflowing 16 bits on the bus.           */
/***************************************************************/
#define Low16bits(x) ((x) & 0xFFFF)

/***************************************************************/
/* Main memory.                                                */
/***************************************************************/
/* MEMORY[A][0] stores the least significant byte of word at word address A
   MEMORY[A][1] stores the most significant byte of word at word address A 
*/

#define WORDS_IN_MEM    0x08000 
int MEMORY[WORDS_IN_MEM][2];

/***************************************************************/

/***************************************************************/

/***************************************************************/
/* LC-3b State info.                                           */
/***************************************************************/
#define LC_3b_REGS 8

int RUN_BIT;	/* run bit */


typedef struct System_Latches_Struct{

  int PC,		/* program counter */
    N,		/* n condition bit */
    Z,		/* z condition bit */
    P;		/* p condition bit */
  int REGS[LC_3b_REGS]; /* register file. */
} System_Latches;

/* Data Structure for Latch */

System_Latches CURRENT_LATCHES, NEXT_LATCHES;

/***************************************************************/
/* A cycle counter.                                            */
/***************************************************************/
int INSTRUCTION_COUNT;

/***************************************************************/
/*                                                             */
/* Procedure : help                                            */
/*                                                             */
/* Purpose   : Print out a list of commands                    */
/*                                                             */
/***************************************************************/
void help() {                                                    
  printf("----------------LC-3b ISIM Help-----------------------\n");
  printf("go               -  run program to completion         \n");
  printf("run n            -  execute program for n instructions\n");
  printf("mdump low high   -  dump memory from low to high      \n");
  printf("rdump            -  dump the register & bus values    \n");
  printf("?                -  display this help menu            \n");
  printf("quit             -  exit the program                  \n\n");
}

/***************************************************************/
/*                                                             */
/* Procedure : cycle                                           */
/*                                                             */
/* Purpose   : Execute a cycle                                 */
/*                                                             */
/***************************************************************/
void cycle() {                                                

  process_instruction();
  CURRENT_LATCHES = NEXT_LATCHES;
  INSTRUCTION_COUNT++;
}

/***************************************************************/
/*                                                             */
/* Procedure : run n                                           */
/*                                                             */
/* Purpose   : Simulate the LC-3b for n cycles                 */
/*                                                             */
/***************************************************************/
void run(int num_cycles) {                                      
  int i;

  if (RUN_BIT == FALSE) {
    printf("Can't simulate, Simulator is halted\n\n");
    return;
  }

  printf("Simulating for %d cycles...\n\n", num_cycles);
  for (i = 0; i < num_cycles; i++) {
    if (CURRENT_LATCHES.PC == 0x0000) {
	    RUN_BIT = FALSE;
	    printf("Simulator halted\n\n");
	    break;
    }
    cycle();
  }
}

/***************************************************************/
/*                                                             */
/* Procedure : go                                              */
/*                                                             */
/* Purpose   : Simulate the LC-3b until HALTed                 */
/*                                                             */
/***************************************************************/
void go() {                                                     
  if (RUN_BIT == FALSE) {
    printf("Can't simulate, Simulator is halted\n\n");
    return;
  }

  printf("Simulating...\n\n");
  while (CURRENT_LATCHES.PC != 0x0000)
    cycle();
  RUN_BIT = FALSE;
  printf("Simulator halted\n\n");
}

/***************************************************************/ 
/*                                                             */
/* Procedure : mdump                                           */
/*                                                             */
/* Purpose   : Dump a word-aligned region of memory to the     */
/*             output file.                                    */
/*                                                             */
/***************************************************************/
void mdump(FILE * dumpsim_file, int start, int stop) {          
  int address; /* this is a byte address */

  printf("\nMemory content [0x%.4x..0x%.4x] :\n", start, stop);
  printf("-------------------------------------\n");
  for (address = (start >> 1); address <= (stop >> 1); address++)
    printf("  0x%.4x (%d) : 0x%.2x%.2x\n", address << 1, address << 1, MEMORY[address][1], MEMORY[address][0]);
  printf("\n");

  /* dump the memory contents into the dumpsim file */
  fprintf(dumpsim_file, "\nMemory content [0x%.4x..0x%.4x] :\n", start, stop);
  fprintf(dumpsim_file, "-------------------------------------\n");
  for (address = (start >> 1); address <= (stop >> 1); address++)
    fprintf(dumpsim_file, " 0x%.4x (%d) : 0x%.2x%.2x\n", address << 1, address << 1, MEMORY[address][1], MEMORY[address][0]);
  fprintf(dumpsim_file, "\n");
  fflush(dumpsim_file);
}

/***************************************************************/
/*                                                             */
/* Procedure : rdump                                           */
/*                                                             */
/* Purpose   : Dump current register and bus values to the     */   
/*             output file.                                    */
/*                                                             */
/***************************************************************/
void rdump(FILE * dumpsim_file) {                               
  int k; 

  printf("\nCurrent register/bus values :\n");
  printf("-------------------------------------\n");
  printf("Instruction Count : %d\n", INSTRUCTION_COUNT);
  printf("PC                : 0x%.4x\n", CURRENT_LATCHES.PC);
  printf("CCs: N = %d  Z = %d  P = %d\n", CURRENT_LATCHES.N, CURRENT_LATCHES.Z, CURRENT_LATCHES.P);
  printf("Registers:\n");
  for (k = 0; k < LC_3b_REGS; k++)
    printf("%d: 0x%.4x\n", k, CURRENT_LATCHES.REGS[k]);
  printf("\n");

  /* dump the state information into the dumpsim file */
  fprintf(dumpsim_file, "\nCurrent register/bus values :\n");
  fprintf(dumpsim_file, "-------------------------------------\n");
  fprintf(dumpsim_file, "Instruction Count : %d\n", INSTRUCTION_COUNT);
  fprintf(dumpsim_file, "PC                : 0x%.4x\n", CURRENT_LATCHES.PC);
  fprintf(dumpsim_file, "CCs: N = %d  Z = %d  P = %d\n", CURRENT_LATCHES.N, CURRENT_LATCHES.Z, CURRENT_LATCHES.P);
  fprintf(dumpsim_file, "Registers:\n");
  for (k = 0; k < LC_3b_REGS; k++)
    fprintf(dumpsim_file, "%d: 0x%.4x\n", k, CURRENT_LATCHES.REGS[k]);
  fprintf(dumpsim_file, "\n");
  fflush(dumpsim_file);
}

/***************************************************************/
/*                                                             */
/* Procedure : get_command                                     */
/*                                                             */
/* Purpose   : Read a command from standard input.             */  
/*                                                             */
/***************************************************************/
void get_command(FILE * dumpsim_file) {                         
  char buffer[20];
  int start, stop, cycles;

  printf("LC-3b-SIM> ");

  scanf("%s", buffer);
  printf("\n");

  switch(buffer[0]) {
  case 'G':
  case 'g':
    go();
    break;

  case 'M':
  case 'm':
    scanf("%i %i", &start, &stop);
    mdump(dumpsim_file, start, stop);
    break;

  case '?':
    help();
    break;
  case 'Q':
  case 'q':
    printf("Bye.\n");
    exit(0);

  case 'R':
  case 'r':
    if (buffer[1] == 'd' || buffer[1] == 'D')
	    rdump(dumpsim_file);
    else {
	    scanf("%d", &cycles);
	    run(cycles);
    }
    break;

  default:
    printf("Invalid Command\n");
    break;
  }
}

/***************************************************************/
/*                                                             */
/* Procedure : init_memory                                     */
/*                                                             */
/* Purpose   : Zero out the memory array                       */
/*                                                             */
/***************************************************************/
void init_memory() {                                           
  int i;

  for (i=0; i < WORDS_IN_MEM; i++) {
    MEMORY[i][0] = 0;
    MEMORY[i][1] = 0;
  }
}

/**************************************************************/
/*                                                            */
/* Procedure : load_program                                   */
/*                                                            */
/* Purpose   : Load program and service routines into mem.    */
/*                                                            */
/**************************************************************/
void load_program(char *program_filename) {                   
  FILE * prog;
  int ii, word, program_base;

  /* Open program file. */
  prog = fopen(program_filename, "r");
  if (prog == NULL) {
    printf("Error: Can't open program file %s\n", program_filename);
    exit(-1);
  }

  /* Read in the program. */
  if (fscanf(prog, "%x\n", &word) != EOF)
    program_base = word >> 1;
  else {
    printf("Error: Program file is empty\n");
    exit(-1);
  }

  ii = 0;
  while (fscanf(prog, "%x\n", &word) != EOF) {
    /* Make sure it fits. */
    if (program_base + ii >= WORDS_IN_MEM) {
	    printf("Error: Program file %s is too long to fit in memory. %x\n",
             program_filename, ii);
	    exit(-1);
    }

    /* Write the word to memory array. */
    MEMORY[program_base + ii][0] = word & 0x00FF;
    MEMORY[program_base + ii][1] = (word >> 8) & 0x00FF;
    ii++;
  }

  if (CURRENT_LATCHES.PC == 0) CURRENT_LATCHES.PC = (program_base << 1);

  printf("Read %d words from program into memory.\n\n", ii);
}

/************************************************************/
/*                                                          */
/* Procedure : initialize                                   */
/*                                                          */
/* Purpose   : Load machine language program                */ 
/*             and set up initial state of the machine.     */
/*                                                          */
/************************************************************/
void initialize(char *program_filename, int num_prog_files) { 
  int i;

  init_memory();
  for ( i = 0; i < num_prog_files; i++ ) {
    load_program(program_filename);
    while(*program_filename++ != '\0');
  }
  CURRENT_LATCHES.Z = 1;  
  NEXT_LATCHES = CURRENT_LATCHES;
    
  RUN_BIT = TRUE;
}

/***************************************************************/
/*                                                             */
/* Procedure : main                                            */
/*                                                             */
/***************************************************************/
int main(int argc, char *argv[]) {                              
  FILE * dumpsim_file;

  /* Error Checking */
  if (argc < 2) {
    printf("Error: usage: %s <program_file_1> <program_file_2> ...\n",
           argv[0]);
    exit(1);
  }

  printf("LC-3b Simulator\n\n");

  initialize(argv[1], argc - 1);

  if ( (dumpsim_file = fopen( "dumpsim", "w" )) == NULL ) {
    printf("Error: Can't open dumpsim file\n");
    exit(-1);
  }

  while (1)
    get_command(dumpsim_file);
    
}

/***************************************************************/
/* Do not modify the above code.
   You are allowed to use the following global variables in your
   code. These are defined above.

   MEMORY

   CURRENT_LATCHES
   NEXT_LATCHES

   You may define your own local/global variables and functions.
   You may use the functions to get at the control bits defined
   above.

    Begin your code here 	  			       
    CURRENT_LATCHES - Current CPU state (read from this)

    CURRENT_LATCHES.PC - Current program counter
    CURRENT_LATCHES.REGS[0-7] - Current register values
    CURRENT_LATCHES.N, .Z, .P - Current condition codes


    NEXT_LATCHES - Next CPU state (write to this)

    Same structure as CURRENT_LATCHES
    Updated values take effect after cycle() completes


    MEMORY[address][0/1] - Main memory

    MEMORY[addr][0] - Least significant byte
    MEMORY[addr][1] - Most significant byte


    RUN_BIT - Controls if simulator continues running
    Low16bits(x) - Macro to keep values within 16-bit range
   
   */

   
/***************************************************************/

int readWord(int address)
{
    //bytes
    int mostSig = (MEMORY[address >> 1][1] & 0xFF) << 8;
    int leastSig = MEMORY[address >> 1][0] & 0xFF; //for possible sign extension
    //0x12 and 0x34 = 0x1234
    //right shift leastSig 2, OR Both
    mostSig |= leastSig;
    return mostSig;
    
}
//byte memory works like this:
//readByte(3000) -> MEM[address][0]
//readByte(3001) -> MEM[address][1]
// ...
int readByte(int address)
{
    return MEMORY[address >> 1][address & 0x1] & 0xFF; //if the 1st bit is a 1, its odd so return MSB else LSB
    //return memory at MEMORY[word mem (byte shifted 1)][0th bit]
}
void writeWord(int address, int value)
{
    //value = 0x1234
    //mostSig = 0x12
    //leastSig must = 0x34
    value &= 0xFFFF;
    MEMORY[address >> 1][1] = (value >> 8) & 0xFF; //left shift after isolating left 8 bits
    MEMORY[address >> 1][0] = (value & 0xFF); //isolate right 8 bits
    
}
void writeByte(int address, int value)
{
    value &= 0xFF; //not 0xFFFF (16 bits), 1 byte is 8 bits
    MEMORY[address >> 1][address & 0x1] = value;
}
void setCC(int reg) //Check later 
{
    reg &= 0xFFFF; 

    //rewrote if, else if, else statement cool way of doing it
    NEXT_LATCHES.Z = (reg == 0);
    NEXT_LATCHES.N = ((reg & 0x8000) != 0); //1 if the 15 bit is set
    NEXT_LATCHES.P = (!NEXT_LATCHES.Z && !NEXT_LATCHES.N);
}
int extendSign(int bits, int value)
{
    //SEXT
    //make sure to pass in only bits 1-16
    assert(bits >= 1 && bits <= 16);
    int shift = 1 << bits;
    //take an N-bit signed value and extend it to 16 bits
    //do this by adding sign bit to beginning
    //110000 (48) -> 1111 1111 1111 0000 
     //1 << bits gives a number like 0100 0000 0000 subtract 1 -> 0011 1111 1111
    value &= shift -1; //does positive sign extending
    //shift 1 left bits-1 times
    if (value & (1 << (bits-1))) //0000 0000 0011 0000
    {
       //value |= ~signExtended; at risk if 16 bit input
       value -= shift;
    }

    return value;
}


void process_instruction()
{
  /*  function: process_instruction
   *  
   *    Process one instruction at a time  
   *       -Fetch one instruction
   *       -Decode 
   *       -Execute
   *       -Update NEXT_LATCHES
       

    Fetch
    The address in the PC is copied to the Memory Address Register

    The CPU sends a read command to the memory, and the instruction at the address in the MAR is copied to the Memory Data Register

    The instruction in the MDR is then copied to the Current Instruction Register (CIR)

    The PC is incremented to point to the next instruction*/

   int instruction = readWord(CURRENT_LATCHES.PC); 
   int opcode = (instruction >> 12) & 0xF;
   int pcNext = (CURRENT_LATCHES.PC + 2) & 0xFFFF;
   NEXT_LATCHES.PC = pcNext;
   /* QUICK ACCESS
   CURRENT_LATCHES.PC
   IR -> readWord(CURRENT_LATCHES.PC)
   nextPC -> (CURRENT_LATCHES+2) & 0xFFFF

   */
   int DR = ((instruction >> 9) & 0x0007);
   int SR1 = ((instruction >> 6) & 0x0007);

   switch(opcode)
   {
    //BR
    case 0x0: 
    {
    int n = (instruction & 0x0800) ? 1 : 0; //is 11th set?
    int z = (instruction & 0x0400) ? 1 : 0; // 10th
    int p = (instruction & 0x0200) ? 1 : 0; // 9th
    if ((CURRENT_LATCHES.N && n) || (CURRENT_LATCHES.Z && z) || (CURRENT_LATCHES.P && p))
    {
      //if n, z or p bits are 1, NextPC = PC + 2 + SEXT(PCoffset9)
      NEXT_LATCHES.PC = (pcNext + (extendSign(9, (instruction & 0x01FF)) << 1)) & 0xFFFF;
    }
    }
    break;
    //ADD
    case 0x1:
    {
    int bit5 = (instruction & 0x0020) ? 1 : 0; //is 5th bit set?
    int res = 0;
    if (bit5 == 0)
    {
      res = CURRENT_LATCHES.REGS[SR1] + CURRENT_LATCHES.REGS[(instruction & 0x0007)];
      //SR1 + SR2
    }
    else
    {
      res = CURRENT_LATCHES.REGS[SR1] + extendSign(5, instruction & 0x001F);
      //SR1 + imm5
    }
    res &= 0xFFFF;
    NEXT_LATCHES.REGS[DR] = res;
    setCC(res);
    }
    break;
    
    //LDB
    case 0x2:
    {
    //DR = SEXT(mem[BaseR + SEXT(boffset6)]);
    NEXT_LATCHES.REGS[DR] = (extendSign(8, readByte(CURRENT_LATCHES.REGS[SR1] + extendSign(6, instruction & 0x003F)))) & 0xFFFF;
    setCC(NEXT_LATCHES.REGS[DR]);
    }
    break;
    //STB
    case 0x3:
    {
      //mem[BaseR + SEXT(boffset6)] = SR[7:0]; -> writeByte(mem[BaseR + SEXT(boffset6)], SR[7:0]);
      writeByte((CURRENT_LATCHES.REGS[SR1] + extendSign(6, instruction & 0x003F)) & 0xFFFF, CURRENT_LATCHES.REGS[DR] & 0xFF); //address, value
    }
    break;
    //JSR or JSRR
    case 0x4:
    {
      /*TEMP = PC†
      if (bit(11)==0)
          PC = BaseR;
      else
          PC = PC† + LSHF(SEXT(PCoffset11), 1);
      R7 = TEMP;
      */
      int temp = pcNext;
      int bit11 = (instruction & 0x0800) ? 1 : 0; //is 11th bit set?
      
      if (bit11 == 0)
      {
        NEXT_LATCHES.PC = CURRENT_LATCHES.REGS[SR1] & 0xFFFF;
      }
      else
      {
        NEXT_LATCHES.PC = (pcNext + (extendSign(11, instruction & 0x07FF) << 1)) & 0xFFFF;
      }
      NEXT_LATCHES.REGS[7] = temp;
    }
    break;
    //AND
    case 0x5:
    {
      int bit5 = (instruction & 0x0020) ? 1 : 0; //is 5th bit set?
      int res = 0;
      if (bit5 == 0)
      {
        res = CURRENT_LATCHES.REGS[SR1] & CURRENT_LATCHES.REGS[(instruction & 0x0007)];
        //SR1 + SR2
      }
      else
      {
        res = CURRENT_LATCHES.REGS[SR1] & extendSign(5, instruction & 0x001F);
        //SR1 + imm5
      }
      res &= 0xFFFF;
      NEXT_LATCHES.REGS[DR] = res;
      setCC(res);
    }
    break;
    //LDW
    case 0x6:
    {
      NEXT_LATCHES.REGS[DR] = (readWord(CURRENT_LATCHES.REGS[SR1] + (extendSign(6, instruction & 0x003F) << 1))) & 0xFFFF;
      setCC(NEXT_LATCHES.REGS[DR]);
    }
    break;
    //STW
    case 0x7:
    {
      writeWord((CURRENT_LATCHES.REGS[SR1] + (extendSign(6, instruction & 0x003F) << 1)) & 0xFFFF, CURRENT_LATCHES.REGS[DR] & 0xFFFF); //address, value
    }
    break;
    //XOR
    case 0x9:
    {
      int bit5 = (instruction & 0x0020) ? 1 : 0; //is 5th bit set?
      int res = 0;
      if (bit5 == 0)
      {
        res = CURRENT_LATCHES.REGS[SR1] ^ CURRENT_LATCHES.REGS[(instruction & 0x0007)];
        //SR1 + SR2
      }
      else
      {
        res = CURRENT_LATCHES.REGS[SR1] ^ extendSign(5, instruction & 0x001F);
        //SR1 + imm5
      }
      res &= 0xFFFF;
      NEXT_LATCHES.REGS[DR] = res;
      setCC(res);
      break;
    }
    //skip 1010 and 1011
    //JMP
    case 0xC:
    {
      NEXT_LATCHES.PC = CURRENT_LATCHES.REGS[SR1];
      break;
    }
    //SHF
    case 0xD:
    {
      int bit4 = (instruction & 0x0010) ? 1 : 0;
      int bit5 = (instruction & 0x0020) ? 1 : 0;
      int res;
      if (bit4 == 0 && bit5 == 0)
      {
        res = ((unsigned int)(CURRENT_LATCHES.REGS[SR1] & 0xFFFF) << (instruction & 0xF));
      }
      else if (bit5 == 0)
      {
        res = ((unsigned int)(CURRENT_LATCHES.REGS[SR1] & 0xFFFF) >> (instruction & 0xF));
      }
      else
      {
        res = (CURRENT_LATCHES.REGS[SR1] & 0xFFFF) >> (instruction & 0xF);
        int sign = (CURRENT_LATCHES.REGS[SR1] & 0xFFFF) & 0x8000;
        if (sign && (instruction & 0xF))
        {
          res |= Low16bits(0xFFFF << (16- (instruction & 0xF)));
        }
      }
      NEXT_LATCHES.REGS[DR] = res & 0xFFFF;
      setCC(NEXT_LATCHES.REGS[DR]);
      
    }
    break;
    //LEA
    case 0xE:
    {
      //does not set condition codes
      NEXT_LATCHES.REGS[DR] = (pcNext + (extendSign(9, (instruction & 0x01FF)) << 1)) & 0xFFFF;
    }
    break;
    //TRAP
    case 0xF:
    {
      NEXT_LATCHES.REGS[7] = pcNext;
      NEXT_LATCHES.PC = readWord(((instruction & 0xFF) << 1) & 0xFFFF) & 0xFFFF;
    }
    break;

    default:
    break;

   }


   //NEXT_LATCHES.PC = CURRENT_LATCHES.PC + 2;
}


