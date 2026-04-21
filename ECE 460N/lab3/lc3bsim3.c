/*
    Name 1: Akshay Santosh
    UTEID 1: as235628
*/

/***************************************************************/
/*                                                             */
/*   LC-3b Simulator                                           */
/*                                                             */
/*   EE 460N                                                   */
/*   The University of Texas at Austin                         */
/*                                                             */
/***************************************************************/

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

/***************************************************************/
/*                                                             */
/* Files:  ucode        Microprogram file                      */
/*         isaprogram   LC-3b machine language program file    */
/*                                                             */
/***************************************************************/

/***************************************************************/
/* These are the functions you'll have to write.               */
/***************************************************************/

void eval_micro_sequencer();
void cycle_memory();
void eval_bus_drivers();
void drive_bus();
void latch_datapath_values();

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
/* Definition of the control store layout.                     */
/***************************************************************/
#define CONTROL_STORE_ROWS 64
#define INITIAL_STATE_NUMBER 18

/***************************************************************/
/* Definition of bit order in control store word.              */
/***************************************************************/
enum CS_BITS {                                                  
    IRD,
    COND1, COND0,
    J5, J4, J3, J2, J1, J0,
    LD_MAR,
    LD_MDR,
    LD_IR,
    LD_BEN,
    LD_REG,
    LD_CC,
    LD_PC,
    GATE_PC,
    GATE_MDR,
    GATE_ALU,
    GATE_MARMUX,
    GATE_SHF,
    PCMUX1, PCMUX0,
    DRMUX,
    SR1MUX,
    ADDR1MUX,
    ADDR2MUX1, ADDR2MUX0,
    MARMUX,
    ALUK1, ALUK0,
    MIO_EN,
    R_W,
    DATA_SIZE,
    LSHF1,
    CONTROL_STORE_BITS
} CS_BITS;

/***************************************************************/
/* Functions to get at the control bits.                       */
/***************************************************************/
int GetIRD(int *x)           { return(x[IRD]); }
int GetCOND(int *x)          { return((x[COND1] << 1) + x[COND0]); }
int GetJ(int *x)             { return((x[J5] << 5) + (x[J4] << 4) +
				      (x[J3] << 3) + (x[J2] << 2) +
				      (x[J1] << 1) + x[J0]); }
int GetLD_MAR(int *x)        { return(x[LD_MAR]); }
int GetLD_MDR(int *x)        { return(x[LD_MDR]); }
int GetLD_IR(int *x)         { return(x[LD_IR]); }
int GetLD_BEN(int *x)        { return(x[LD_BEN]); }
int GetLD_REG(int *x)        { return(x[LD_REG]); }
int GetLD_CC(int *x)         { return(x[LD_CC]); }
int GetLD_PC(int *x)         { return(x[LD_PC]); }
int GetGATE_PC(int *x)       { return(x[GATE_PC]); }
int GetGATE_MDR(int *x)      { return(x[GATE_MDR]); }
int GetGATE_ALU(int *x)      { return(x[GATE_ALU]); }
int GetGATE_MARMUX(int *x)   { return(x[GATE_MARMUX]); }
int GetGATE_SHF(int *x)      { return(x[GATE_SHF]); }
int GetPCMUX(int *x)         { return((x[PCMUX1] << 1) + x[PCMUX0]); }
int GetDRMUX(int *x)         { return(x[DRMUX]); }
int GetSR1MUX(int *x)        { return(x[SR1MUX]); }
int GetADDR1MUX(int *x)      { return(x[ADDR1MUX]); }
int GetADDR2MUX(int *x)      { return((x[ADDR2MUX1] << 1) + x[ADDR2MUX0]); }
int GetMARMUX(int *x)        { return(x[MARMUX]); }
int GetALUK(int *x)          { return((x[ALUK1] << 1) + x[ALUK0]); }
int GetMIO_EN(int *x)        { return(x[MIO_EN]); }
int GetR_W(int *x)           { return(x[R_W]); }
int GetDATA_SIZE(int *x)     { return(x[DATA_SIZE]); } 
int GetLSHF1(int *x)         { return(x[LSHF1]); }

/***************************************************************/
/* The control store rom.                                      */
/***************************************************************/
int CONTROL_STORE[CONTROL_STORE_ROWS][CONTROL_STORE_BITS];

/***************************************************************/
/* Main memory.                                                */
/***************************************************************/
/* MEMORY[A][0] stores the least significant byte of word at word address A
   MEMORY[A][1] stores the most significant byte of word at word address A 
   There are two write enable signals, one for each byte. WE0 is used for 
   the least significant byte of a word. WE1 is used for the most significant 
   byte of a word. */

#define WORDS_IN_MEM    0x08000 
#define MEM_CYCLES      5
int MEMORY[WORDS_IN_MEM][2];

/***************************************************************/

/***************************************************************/

/***************************************************************/
/* LC-3b State info.                                           */
/***************************************************************/
#define LC_3b_REGS 8

int RUN_BIT;	/* run bit */
int BUS;	/* value of the bus */

typedef struct System_Latches_Struct{

int PC,		/* program counter */
    MDR,	/* memory data register */
    MAR,	/* memory address register */
    IR,		/* instruction register */
    N,		/* n condition bit */
    Z,		/* z condition bit */
    P,		/* p condition bit */
    BEN;        /* ben register */

int READY;	/* ready bit */
  /* The ready bit is also latched as you dont want the memory system to assert it 
     at a bad point in the cycle*/

int REGS[LC_3b_REGS]; /* register file. */

int MICROINSTRUCTION[CONTROL_STORE_BITS]; /* The microintruction */

int STATE_NUMBER; /* Current State Number - Provided for debugging */ 
} System_Latches;

/* Data Structure for Latch */

System_Latches CURRENT_LATCHES, NEXT_LATCHES;

/***************************************************************/
/* A cycle counter.                                            */
/***************************************************************/
int CYCLE_COUNT;

/***************************************************************/
/*                                                             */
/* Procedure : help                                            */
/*                                                             */
/* Purpose   : Print out a list of commands.                   */
/*                                                             */
/***************************************************************/
void help() {                                                    
    printf("----------------LC-3bSIM Help-------------------------\n");
    printf("go               -  run program to completion       \n");
    printf("run n            -  execute program for n cycles    \n");
    printf("mdump low high   -  dump memory from low to high    \n");
    printf("rdump            -  dump the register & bus values  \n");
    printf("?                -  display this help menu          \n");
    printf("quit             -  exit the program                \n\n");
}

/***************************************************************/
/*                                                             */
/* Procedure : cycle                                           */
/*                                                             */
/* Purpose   : Execute a cycle                                 */
/*                                                             */
/***************************************************************/
void cycle() {                                                

  eval_micro_sequencer();   
  cycle_memory();
  eval_bus_drivers();
  drive_bus();
  latch_datapath_values();

  CURRENT_LATCHES = NEXT_LATCHES;

  CYCLE_COUNT++;
}

/***************************************************************/
/*                                                             */
/* Procedure : run n                                           */
/*                                                             */
/* Purpose   : Simulate the LC-3b for n cycles.                 */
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
/* Purpose   : Simulate the LC-3b until HALTed.                 */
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
    printf("Cycle Count  : %d\n", CYCLE_COUNT);
    printf("PC           : 0x%.4x\n", CURRENT_LATCHES.PC);
    printf("IR           : 0x%.4x\n", CURRENT_LATCHES.IR);
    printf("STATE_NUMBER : 0x%.4x\n\n", CURRENT_LATCHES.STATE_NUMBER);
    printf("BUS          : 0x%.4x\n", BUS);
    printf("MDR          : 0x%.4x\n", CURRENT_LATCHES.MDR);
    printf("MAR          : 0x%.4x\n", CURRENT_LATCHES.MAR);
    printf("CCs: N = %d  Z = %d  P = %d\n", CURRENT_LATCHES.N, CURRENT_LATCHES.Z, CURRENT_LATCHES.P);
    printf("Registers:\n");
    for (k = 0; k < LC_3b_REGS; k++)
	printf("%d: 0x%.4x\n", k, CURRENT_LATCHES.REGS[k]);
    printf("\n");

    /* dump the state information into the dumpsim file */
    fprintf(dumpsim_file, "\nCurrent register/bus values :\n");
    fprintf(dumpsim_file, "-------------------------------------\n");
    fprintf(dumpsim_file, "Cycle Count  : %d\n", CYCLE_COUNT);
    fprintf(dumpsim_file, "PC           : 0x%.4x\n", CURRENT_LATCHES.PC);
    fprintf(dumpsim_file, "IR           : 0x%.4x\n", CURRENT_LATCHES.IR);
    fprintf(dumpsim_file, "STATE_NUMBER : 0x%.4x\n\n", CURRENT_LATCHES.STATE_NUMBER);
    fprintf(dumpsim_file, "BUS          : 0x%.4x\n", BUS);
    fprintf(dumpsim_file, "MDR          : 0x%.4x\n", CURRENT_LATCHES.MDR);
    fprintf(dumpsim_file, "MAR          : 0x%.4x\n", CURRENT_LATCHES.MAR);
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
/* Procedure : init_control_store                              */
/*                                                             */
/* Purpose   : Load microprogram into control store ROM        */ 
/*                                                             */
/***************************************************************/
void init_control_store(char *ucode_filename) {                 
    FILE *ucode;
    int i, j, index;
    char line[200];

    printf("Loading Control Store from file: %s\n", ucode_filename);

    /* Open the micro-code file. */
    if ((ucode = fopen(ucode_filename, "r")) == NULL) {
	printf("Error: Can't open micro-code file %s\n", ucode_filename);
	exit(-1);
    }

    /* Read a line for each row in the control store. */
    for(i = 0; i < CONTROL_STORE_ROWS; i++) {
	if (fscanf(ucode, "%[^\n]\n", line) == EOF) {
	    printf("Error: Too few lines (%d) in micro-code file: %s\n",
		   i, ucode_filename);
	    exit(-1);
	}

	/* Put in bits one at a time. */
	index = 0;

	for (j = 0; j < CONTROL_STORE_BITS; j++) {
	    /* Needs to find enough bits in line. */
	    if (line[index] == '\0') {
		printf("Error: Too few control bits in micro-code file: %s\nLine: %d\n",
		       ucode_filename, i);
		exit(-1);
	    }
	    if (line[index] != '0' && line[index] != '1') {
		printf("Error: Unknown value in micro-code file: %s\nLine: %d, Bit: %d\n",
		       ucode_filename, i, j);
		exit(-1);
	    }

	    /* Set the bit in the Control Store. */
	    CONTROL_STORE[i][j] = (line[index] == '0') ? 0:1;
	    index++;
	}

	/* Warn about extra bits in line. */
	if (line[index] != '\0')
	    printf("Warning: Extra bit(s) in control store file %s. Line: %d\n",
		   ucode_filename, i);
    }
    printf("\n");
}

/************************************************************/
/*                                                          */
/* Procedure : init_memory                                  */
/*                                                          */
/* Purpose   : Zero out the memory array                    */
/*                                                          */
/************************************************************/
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

/***************************************************************/
/*                                                             */
/* Procedure : initialize                                      */
/*                                                             */
/* Purpose   : Load microprogram and machine language program  */ 
/*             and set up initial state of the machine.        */
/*                                                             */
/***************************************************************/
void initialize(char *ucode_filename, char *program_filename, int num_prog_files) { 
    int i;
    init_control_store(ucode_filename);

    init_memory();
    for ( i = 0; i < num_prog_files; i++ ) {
	load_program(program_filename);
	while(*program_filename++ != '\0');
    }
    CURRENT_LATCHES.Z = 1;
    CURRENT_LATCHES.STATE_NUMBER = INITIAL_STATE_NUMBER;
    memcpy(CURRENT_LATCHES.MICROINSTRUCTION, CONTROL_STORE[INITIAL_STATE_NUMBER], sizeof(int)*CONTROL_STORE_BITS);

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
    if (argc < 3) {
	printf("Error: usage: %s <micro_code_file> <program_file_1> <program_file_2> ...\n",
	       argv[0]);
	exit(1);
    }

    printf("LC-3b Simulator\n\n");

    initialize(argv[1], argv[2], argc - 2);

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

   CONTROL_STORE
   MEMORY
   BUS

   CURRENT_LATCHES
   NEXT_LATCHES

   You may define your own local/global variables and functions.
   You may use the functions to get at the control bits defined
   above.

   Begin your code here 	  			       */
/***************************************************************/


void eval_micro_sequencer() 
{

  /* 
   * Evaluate the address of the next state according to the 
   * micro sequencer logic. Latch the next microinstruction.
   */
    //determines next state
    //GetIRD = 1, next state IR[15:12]
    //else cond bits
    //00 - next state = GetJ
    //01 - if ready high, GetJ | 0x02
    //10 - if BEN high, GetJ | 0x04
    //11 - if IR[11] high, GetJ 0x01
    int state_curr = CURRENT_LATCHES.STATE_NUMBER;

    if (GetIRD(CONTROL_STORE[state_curr]) == 1)
    {
        NEXT_LATCHES.STATE_NUMBER = (uint8_t) (CURRENT_LATCHES.IR >> 12) & 0xF; //8 bit
    }
    else
    {
        int i = GetJ(CONTROL_STORE[state_curr]);
        if (GetCOND(CONTROL_STORE[state_curr]) == 0) //00
        {      
        }
        else if (GetCOND(CONTROL_STORE[state_curr]) == 1) //01
        {
            i |= ((CURRENT_LATCHES.READY != 0) << 1);
        }
        else if(GetCOND(CONTROL_STORE[state_curr]) == 2) //10
        {
            i |= ((CURRENT_LATCHES.BEN & 1) << 2);
        }
        else if (GetCOND(CONTROL_STORE[state_curr]) == 3) //11
        {
            i |= ((CURRENT_LATCHES.IR >> 11) & 1);
        }
        else
        {
            printf("error");
        }
        NEXT_LATCHES.STATE_NUMBER = i;
    }

    for (int j = 0; j < CONTROL_STORE_BITS; j++)
    NEXT_LATCHES.MICROINSTRUCTION[j] = CONTROL_STORE[NEXT_LATCHES.STATE_NUMBER][j];


}

int amountOfCycles = 0; //keep track outside method
void cycle_memory() 
{
  /* 
   * This function emulates memory and the WE logic. 
   * Keep track of which cycle of MEMEN we are dealing with.  
   * If fourth, we need to latch Ready bit at the end of 
   * cycle to prepare microsequencer for the fifth cycle.  
   */
    //if you arent accessing memory, terminate
    //while counter < 4 set ready to 0 -> tells u whether to stall or not
    //after counter hits 4, either rd or wr
    //pull 2B from memory
    if (!CURRENT_LATCHES.MICROINSTRUCTION[MIO_EN])
    {
        amountOfCycles = 0;
        return;
    }

    amountOfCycles++;
    NEXT_LATCHES.READY = 0;

    if (amountOfCycles == 4)
    {
        int state = CURRENT_LATCHES.STATE_NUMBER;
        int addr  = CURRENT_LATCHES.MAR / 2;
        int isWrite = GetR_W(CONTROL_STORE[state]);
        
        if (!isWrite) 
            NEXT_LATCHES.MDR = (MEMORY[addr][0] & 0xFF) | ((MEMORY[addr][1] & 0xFF) << 8);
        else 
        {
            int isByte = (GetDATA_SIZE(CONTROL_STORE[state]) == 0);
            
            if (isByte) 
            {
                int bank = CURRENT_LATCHES.MAR % 2;
                MEMORY[addr][bank] = (bank == 0) ? (CURRENT_LATCHES.MDR & 0xFF) : ((CURRENT_LATCHES.MDR >> 8) & 0xFF);
            } 
            else 
            {
                MEMORY[addr][0] = CURRENT_LATCHES.MDR & 0xFF;
                MEMORY[addr][1] = (CURRENT_LATCHES.MDR >> 8) & 0xFF;
            }
        }
        NEXT_LATCHES.READY = 1;
    }

    if (amountOfCycles >= 5)
    amountOfCycles = 0;

}
int sign_ext(int val, int bits) 
{
    int sign_bit = 1 << (bits - 1);
    if (val & sign_bit)
        return val | (~(sign_bit - 1));
    return val;
}

int MU = 0;
int g8MARMUX = 0;
int g8PC = 0;
int g8ALU = 0;
int g8SHF = 0;
int g8MDR = 0;

void eval_marmux() 
{
    if (CURRENT_LATCHES.MICROINSTRUCTION[MARMUX] == 0) 
        g8MARMUX = (CURRENT_LATCHES.IR & 0x00FF) << 1;
    
    int addr1 = 0;
    if (CURRENT_LATCHES.MICROINSTRUCTION[ADDR1MUX] == 0) 
        addr1 = CURRENT_LATCHES.PC;
    else 
    {
        int BaseR = (CURRENT_LATCHES.IR & 0x1C0) >> 6;
        BaseR = CURRENT_LATCHES.REGS[BaseR];
        addr1 = BaseR;
    }

    int addr2mux  = 0;
    int addr2mux0 = CURRENT_LATCHES.MICROINSTRUCTION[ADDR2MUX0];
    int addr2mux1 = CURRENT_LATCHES.MICROINSTRUCTION[ADDR2MUX1];
    int curr_instr = CURRENT_LATCHES.IR;

    if ((addr2mux1 == 0) && (addr2mux0 == 0)) 
    addr2mux = 0;
    if ((addr2mux1 == 0) && (addr2mux0 == 1)) 
    addr2mux = sign_ext(curr_instr & 0x3F,  6);
    if ((addr2mux1 == 1) && (addr2mux0 == 0)) 
    addr2mux = sign_ext(curr_instr & 0x1FF, 9);
    if ((addr2mux1 == 1) && (addr2mux0 == 1)) 
    addr2mux = sign_ext(curr_instr & 0x7FF, 11);

    int offset = GetLSHF1(CURRENT_LATCHES.MICROINSTRUCTION) ? (addr2mux << 1) : addr2mux;
    MU = Low16bits(offset + addr1);

    if (CURRENT_LATCHES.MICROINSTRUCTION[MARMUX] == 1)
    g8MARMUX = MU;
}

void eval_alu() 
{
    int sr1 = 0;
    int sr2 = 0;
    int alu_res = 0;

    if (CURRENT_LATCHES.MICROINSTRUCTION[SR1MUX] == 0)
        sr1 = (CURRENT_LATCHES.IR & 0xE00) >> 9;
    else
        sr1 = (CURRENT_LATCHES.IR & 0x1C0) >> 6;
    sr1 = CURRENT_LATCHES.REGS[sr1];

    if ((CURRENT_LATCHES.IR & 0x20) == 0x20) 
        sr2 = sign_ext(CURRENT_LATCHES.IR & 0x1F, 5);
    else 
    {
        sr2 = CURRENT_LATCHES.IR & 0x7;
        sr2 = CURRENT_LATCHES.REGS[sr2];
    }

    if ((CURRENT_LATCHES.MICROINSTRUCTION[ALUK1] == 0) && (CURRENT_LATCHES.MICROINSTRUCTION[ALUK0] == 0)) 
    alu_res = (sr1 + sr2) & 0xFFFF;
    else if ((CURRENT_LATCHES.MICROINSTRUCTION[ALUK1] == 0) && (CURRENT_LATCHES.MICROINSTRUCTION[ALUK0] == 1)) 
    alu_res = (sr1 & sr2) & 0xFFFF;
    else if ((CURRENT_LATCHES.MICROINSTRUCTION[ALUK1] == 1) && (CURRENT_LATCHES.MICROINSTRUCTION[ALUK0] == 0)) 
    alu_res = (sr1 ^ sr2) & 0xFFFF;
    else if ((CURRENT_LATCHES.MICROINSTRUCTION[ALUK1] == 1) && (CURRENT_LATCHES.MICROINSTRUCTION[ALUK0] == 1)) 
    alu_res = (sr1) & 0xFFFF;

    g8ALU = alu_res;
}

void eval_shf() 
{
    int sr1 = 0;
    if (CURRENT_LATCHES.MICROINSTRUCTION[SR1MUX] == 0)
        sr1 = (CURRENT_LATCHES.IR & 0xE00) >> 9;
    else
        sr1 = (CURRENT_LATCHES.IR & 0x1C0) >> 6;
    sr1 = CURRENT_LATCHES.REGS[sr1];

    int amount = CURRENT_LATCHES.IR & 0x000F;

    if ((CURRENT_LATCHES.IR & 0x0010) == 0)        
        g8SHF = (sr1 << amount) & 0xFFFF;
    else 
    {
        int result = (sr1 & 0xFFFF) >> amount;        
        
        if ((CURRENT_LATCHES.IR & 0x0020) != 0) 
        {    
            if (sr1 & 0x8000) 
            {                       
                for (int k = 0; k < amount; k++)
                    result |= (0x8000 >> k);          
            }
        }
        g8SHF = result & 0xFFFF;
    }
}

void eval_mdr() 
{
    if (CURRENT_LATCHES.MICROINSTRUCTION[DATA_SIZE] == 0) 
    {
        if ((CURRENT_LATCHES.MAR % 2) == 0) 
            g8MDR = sign_ext(CURRENT_LATCHES.MDR & 0x00FF, 8);
        else 
            g8MDR = sign_ext((CURRENT_LATCHES.MDR >> 8) & 0xFF, 8);
    }
    else 
        g8MDR = CURRENT_LATCHES.MDR;

}

void eval_bus_drivers() 
{
    /* 
   * Datapath routine emulating operations before driving the bus.
   * Evaluate the input of tristate drivers 
   *             Gate_MARMUX,
   *		 Gate_PC,
   *		 Gate_ALU,
   *		 Gate_SHF,
   *		 Gate_MDR.
   need to create vars for these plus an adder var
   */   
    eval_marmux();
    g8PC = CURRENT_LATCHES.PC; //eval PC
    eval_alu();
    eval_shf();
    eval_mdr();
}


void drive_bus() 
{

  /* 
   * Datapath routine for driving the bus from one of the 5 possible 
   * tristate drivers. 
   */       
   //based on microinstructions you set your bus
   //set 0 worst case

    if(CURRENT_LATCHES.MICROINSTRUCTION[GATE_MARMUX]) 
    BUS = Low16bits(g8MARMUX);
    else if(CURRENT_LATCHES.MICROINSTRUCTION[GATE_PC]) 
    BUS = Low16bits(g8PC);
    else if(CURRENT_LATCHES.MICROINSTRUCTION[GATE_ALU]) 
    BUS = Low16bits(g8ALU);
    else if(CURRENT_LATCHES.MICROINSTRUCTION[GATE_SHF]) 
    BUS = Low16bits(g8SHF);
    else if(CURRENT_LATCHES.MICROINSTRUCTION[GATE_MDR]) 
    BUS = Low16bits(g8MDR);
    else
    BUS = 0;
}


void latch_datapath_values() 
{

  /* 
   * Datapath routine for computing all functions that need to latch
   * values in the data path at the end of this cycle.  Some values
   * require sourcing the bus; therefore, this routine has to come 
   * after drive_bus.


-Update MAR from  bus and hadnle byte-addressing for MDR
-If DATA_SIZE is 0, shift bus value to the upper or lower byte based on whether the address in the MAR is even or odd.
-latch  current bus value into  IR and calculate the BEN bit by comparing the instruction’s n, z, and p bits against the current processor condition codes
-Update the destination register using the DRMUX, [11:9] of the IR or defaults to R7, used for saving return addresses in JSR instructions
-Set the N, Z, and P status flags based on the 16-bit signed value currently on the bus, checking if the result is N Z or P
-Implement 3-way PCMUX that selects the next PC value from either the PC + 2 or the bus or the output of the address adder (MU)



   */       


   if (CURRENT_LATCHES.MICROINSTRUCTION[LD_MAR])
   NEXT_LATCHES.MAR = BUS;
   if(CURRENT_LATCHES.MICROINSTRUCTION[LD_MDR])
   {
     if(!CURRENT_LATCHES.MICROINSTRUCTION[MIO_EN])
     {
        if(!CURRENT_LATCHES.MICROINSTRUCTION[DATA_SIZE] && (CURRENT_LATCHES.MAR % 2) == 0)
        {
            NEXT_LATCHES.MDR =  BUS & 0x00FF;
        }
        else if (!CURRENT_LATCHES.MICROINSTRUCTION[DATA_SIZE])
        {
            NEXT_LATCHES.MDR = (BUS & 0x00FF) << 8;
        }
        else
        {
            NEXT_LATCHES.MDR = BUS;
        }

    }
}

    if (CURRENT_LATCHES.MICROINSTRUCTION[LD_IR] == 1) 
    NEXT_LATCHES.IR = BUS;
    
    
    if (CURRENT_LATCHES.MICROINSTRUCTION[LD_BEN])
    {
        int eleven = (CURRENT_LATCHES.IR & 0x0800) >> 11;
        int ten = (CURRENT_LATCHES.IR & 0x0400) >> 10;
        int nine = (CURRENT_LATCHES.IR & 0x0200) >> 9;

        NEXT_LATCHES.BEN = (eleven & CURRENT_LATCHES.N) | (ten & CURRENT_LATCHES.Z) | (nine & CURRENT_LATCHES.P);
    }
    if (CURRENT_LATCHES.MICROINSTRUCTION[LD_REG] && !CURRENT_LATCHES.MICROINSTRUCTION[DRMUX])
    NEXT_LATCHES.REGS[(CURRENT_LATCHES.IR & 0x0E00) >> 9] = BUS;
    else if (CURRENT_LATCHES.MICROINSTRUCTION[LD_REG])
    NEXT_LATCHES.REGS[7] = BUS;

    if (CURRENT_LATCHES.MICROINSTRUCTION[LD_CC])
    {
        if ((BUS & 0x8000) == 0x8000)
        {
        NEXT_LATCHES.N = 1;
        NEXT_LATCHES.Z = 0;
        NEXT_LATCHES.P = 0;
        }
        else if (BUS == 0) 
        {
        NEXT_LATCHES.N = 0;
        NEXT_LATCHES.Z = 1;
        NEXT_LATCHES.P = 0;
        }
        else 
        {
        NEXT_LATCHES.N = 0;
        NEXT_LATCHES.Z = 0;
        NEXT_LATCHES.P = 1;
        }
    }
    if (CURRENT_LATCHES.MICROINSTRUCTION[LD_PC])
    {
        int pcmux = GetPCMUX(CURRENT_LATCHES.MICROINSTRUCTION);
        if (pcmux == 0)
        NEXT_LATCHES.PC = Low16bits(CURRENT_LATCHES.PC + 2);
        else if (pcmux == 1)
        NEXT_LATCHES.PC = Low16bits(BUS);
        else if (pcmux == 2)
        NEXT_LATCHES.PC = Low16bits(MU);
    }
} 