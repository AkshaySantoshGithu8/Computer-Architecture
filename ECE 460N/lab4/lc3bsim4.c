/*
        Name: Akshay Santosh
        UTEID: as235628
*/

/***************************************************************/
/*                                                             */
/*   LC-3b Simulator                                           */
/*                                                             */
/*   EE 460N                                                   */
/*   The University of Texas at Austin                         */
/*                                                             */
/***************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

#define FALSE 0
#define TRUE  1
#define Low16bits(x) ((x) & 0xFFFF)

#define CONTROL_STORE_ROWS 64
#define INITIAL_STATE_NUMBER 18

/***************************************************************/
/* Definition of bit order in control store word.              */
/***************************************************************/
//thought itd be funny to change up the bits to start with something that wasnt IRD and J and it still works
 enum CS_BITS {
    DATA_SIZE,    
    PCMUX0,       
    GATE_PCM2,    
    LD_MDR,       
    LD_PC,        
    GATE_MARMUX,  
    GATE_SPMUX,   
    GATE_Vector,  
    ALUK0,        
    GATE_ALU,     
    J0,           
    LD_SaveUSP,   
    MARMUX,       
    R_W,          
    ADDR2MUX0,    
    LD_TEMP,      
    COND0,        
    GATE_SHF,     
    LD_Vector,   
    J5,          
    ADDR2MUX1,    
    LD_MAR,       
    SPMUX,        
    PCMUX1,      
    EXCMUX,       
    DRMUX1,       
    IRD,          
    LD_PSR,       
    DRMUX0,       
    GATE_TEMP,    
    GATE_MDR,     
    ADDR1MUX,     
    LD_EX,        
    SR1MUX1,      
    LD_IR,        
    CHK_ALIGN,        
    ALUK1,        
    GATE_PSR,     
    LD_BEN,       
    LD_SavedSSP,   
    GATE_USP,     
    COND1,        
    SR1MUX0,      
    LSHF1,        
    J4,           
    MIO_EN,       
    LD_PRIV,     
    J3,           
    GATE_SSP,     
    J1,          
    LD_REG,       
    LD_CC,        
    GATE_PC,      
    LD_EXCV,     
    COND2,        
    J2,           
    IEMUX,        
    CONTROL_STORE_BITS   
} CS_BITS;


int GetIRD(int *x)        { return x[IRD]; }
int GetCOND(int *x)       { return (x[COND2]<<2)|(x[COND1]<<1)|x[COND0]; }
int GetJ(int *x)          { return (x[J5]<<5)|(x[J4]<<4)|(x[J3]<<3)|(x[J2]<<2)|(x[J1]<<1)|x[J0]; }
int GetLD_MAR(int *x)     { return x[LD_MAR]; }
int GetLD_MDR(int *x)     { return x[LD_MDR]; }
int GetLD_IR(int *x)      { return x[LD_IR]; }
int GetLD_BEN(int *x)     { return x[LD_BEN]; }
int GetLD_REG(int *x)     { return x[LD_REG]; }
int GetLD_CC(int *x)      { return x[LD_CC]; }
int GetLD_PC(int *x)      { return x[LD_PC]; }
int GetGATE_PC(int *x)    { return x[GATE_PC]; }
int GetGATE_MDR(int *x)   { return x[GATE_MDR]; }
int GetGATE_ALU(int *x)   { return x[GATE_ALU]; }
int GetGATE_MARMUX(int *x){ return x[GATE_MARMUX]; }
int GetGATE_SHF(int *x)   { return x[GATE_SHF]; }
int GetPCMUX(int *x)      { return (x[PCMUX1]<<1)|x[PCMUX0]; }
int GetDRMUX(int *x)      { return (x[DRMUX1]<<1)|x[DRMUX0]; }
int GetSR1MUX(int *x)     { return (x[SR1MUX1]<<1)|x[SR1MUX0]; }
int GetADDR1MUX(int *x)   { return x[ADDR1MUX]; }
int GetADDR2MUX(int *x)   { return (x[ADDR2MUX1]<<1)|x[ADDR2MUX0]; }
int GetMARMUX(int *x)     { return x[MARMUX]; }
int GetALUK(int *x)       { return (x[ALUK1]<<1)|x[ALUK0]; }
int GetMIO_EN(int *x)     { return x[MIO_EN]; }
int GetR_W(int *x)        { return x[R_W]; }
int GetDATA_SIZE(int *x)  { return x[DATA_SIZE]; }
int GetLSHF1(int *x)      { return x[LSHF1]; }
int GetSPMUX(int *x)      { return x[SPMUX]; }
int GetEXCMUX(int *x)     { return x[EXCMUX]; }
int GetIEMUX(int *x)      { return x[IEMUX]; }
int GetLD_TEMP(int *x)    { return x[LD_TEMP]; }
int GetLD_PSR(int *x)     { return x[LD_PSR]; }
int GetLD_PRIV(int *x)    { return x[LD_PRIV]; }
int GetLD_SavedSSP(int *x) { return x[LD_SavedSSP]; }
int GetLD_SaveUSP(int *x) { return x[LD_SaveUSP]; }
int GetLD_EX(int *x)      { return x[LD_EX]; }
int GetLD_EXCV(int *x)    { return x[LD_EXCV]; }
int GetLD_Vector(int *x)  { return x[LD_Vector]; }
int GetCHK_ALIGN(int *x)      { return x[CHK_ALIGN]; }
int GetGATE_TEMP(int *x)  { return x[GATE_TEMP]; }
int GetGATE_PSR(int *x)   { return x[GATE_PSR]; }
int GetGATE_PCM2(int *x)  { return x[GATE_PCM2]; }
int GetGATE_SPMUX(int *x) { return x[GATE_SPMUX]; }
int GetGATE_SSP(int *x)   { return x[GATE_SSP]; }
int GetGATE_USP(int *x)   { return x[GATE_USP]; }
int GetGATE_Vector(int *x){ return x[GATE_Vector]; }

int CONTROL_STORE[CONTROL_STORE_ROWS][CONTROL_STORE_BITS];

#define WORDS_IN_MEM 0x08000
#define MEM_CYCLES   5
int MEMORY[WORDS_IN_MEM][2];

#define LC_3b_REGS 8
int RUN_BIT;
int BUS;

typedef struct {
    int PC, MDR, MAR, IR;
    int N, Z, P, BEN, READY;
    int REGS[LC_3b_REGS];
    int MICROINSTRUCTION[CONTROL_STORE_BITS];
    int STATE_NUMBER;
    int INTV, EXCV, SSP;
    int PSR, TEMP, VECTOR, USP, EX, INT;
} System_Latches;

System_Latches CURRENT_LATCHES, NEXT_LATCHES;
int CYCLE_COUNT;

void help() {
    printf("----------------LC-3bSIM Help-------------------------\n");
    printf("go               -  run program to completion\n");
    printf("run n            -  execute program for n cycles\n");
    printf("mdump low high   -  dump memory from low to high\n");
    printf("rdump            -  dump the register & bus values\n");
    printf("?                -  display this help menu\n");
    printf("quit             -  exit the program\n\n");
}

void mdump(FILE * dumpsim_file, int start, int stop) {
    int address; /* this is a byte address */

    printf("\nMemory content [0x%0.4x..0x%0.4x] :\n", start, stop);
    printf("-------------------------------------\n");
    for (address = (start >> 1); address <= (stop >> 1); address++)
	printf("  0x%0.4x (%d) : 0x%0.2x%0.2x\n", address << 1, address << 1, MEMORY[address][1], MEMORY[address][0]);
    printf("\n");

    /* dump the memory contents into the dumpsim file */
    fprintf(dumpsim_file, "\nMemory content [0x%0.4x..0x%0.4x] :\n", start, stop);
    fprintf(dumpsim_file, "-------------------------------------\n");
    for (address = (start >> 1); address <= (stop >> 1); address++)
	fprintf(dumpsim_file, " 0x%0.4x (%d) : 0x%0.2x%0.2x\n", address << 1, address << 1, MEMORY[address][1], MEMORY[address][0]);
    fprintf(dumpsim_file, "\n");
    fflush(dumpsim_file);
}

void rdump(FILE * dumpsim_file) {
    int k;

    printf("\nCurrent register/bus values :\n");
    printf("-------------------------------------\n");
    printf("Cycle Count  : %d\n", CYCLE_COUNT);
    printf("PC           : 0x%0.4x\n", CURRENT_LATCHES.PC);
    printf("IR           : 0x%0.4x\n", CURRENT_LATCHES.IR);
    printf("STATE_NUMBER : 0x%0.4x\n\n", CURRENT_LATCHES.STATE_NUMBER);
    printf("BUS          : 0x%0.4x\n", BUS);
    printf("MDR          : 0x%0.4x\n", CURRENT_LATCHES.MDR);
    printf("MAR          : 0x%0.4x\n", CURRENT_LATCHES.MAR);
    printf("CCs: N = %d  Z = %d  P = %d\n", CURRENT_LATCHES.N, CURRENT_LATCHES.Z, CURRENT_LATCHES.P);
    printf("Registers:\n");
    for (k = 0; k < LC_3b_REGS; k++)
	printf("%d: 0x%0.4x\n", k, CURRENT_LATCHES.REGS[k]);
    printf("\n");

    /* dump the state information into the dumpsim file */
    fprintf(dumpsim_file, "\nCurrent register/bus values :\n");
    fprintf(dumpsim_file, "-------------------------------------\n");
    fprintf(dumpsim_file, "Cycle Count  : %d\n", CYCLE_COUNT);
    fprintf(dumpsim_file, "PC           : 0x%0.4x\n", CURRENT_LATCHES.PC);
    fprintf(dumpsim_file, "IR           : 0x%0.4x\n", CURRENT_LATCHES.IR);
    fprintf(dumpsim_file, "STATE_NUMBER : 0x%0.4x\n\n", CURRENT_LATCHES.STATE_NUMBER);
    fprintf(dumpsim_file, "BUS          : 0x%0.4x\n", BUS);
    fprintf(dumpsim_file, "MDR          : 0x%0.4x\n", CURRENT_LATCHES.MDR);
    fprintf(dumpsim_file, "MAR          : 0x%0.4x\n", CURRENT_LATCHES.MAR);
    fprintf(dumpsim_file, "CCs: N = %d  Z = %d  P = %d\n", CURRENT_LATCHES.N, CURRENT_LATCHES.Z, CURRENT_LATCHES.P);
    fprintf(dumpsim_file, "Registers:\n");
    for (k = 0; k < LC_3b_REGS; k++)
	fprintf(dumpsim_file, "%d: 0x%0.4x\n", k, CURRENT_LATCHES.REGS[k]);
    fprintf(dumpsim_file, "\n");
    fflush(dumpsim_file);
}


void init_memory() {
    int i;
    for (i = 0; i < WORDS_IN_MEM; i++) { MEMORY[i][0] = 0; MEMORY[i][1] = 0; }
}

void load_program(char *fname) {
    FILE *p = fopen(fname, "r");
    int ii, word, base;
    if (!p) { printf("Error: Can't open program file %s\n", fname); exit(-1); }
    if (fscanf(p, "%x\n", &word) == EOF) { printf("Error: Program file empty\n"); exit(-1); }
    base = word >> 1;
    ii = 0;
    while (fscanf(p, "%x\n", &word) != EOF) {
        if (base + ii >= WORDS_IN_MEM) {
            printf("Error: Program %s too long. %x\n", fname, ii); exit(-1);
        }
        MEMORY[base+ii][0] = word & 0x00FF;
        MEMORY[base+ii][1] = (word >> 8) & 0x00FF;
        ii++;
    }
    if (CURRENT_LATCHES.PC == 0) CURRENT_LATCHES.PC = base << 1;
    printf("Read %d words from program into memory.\n\n", ii);
}

void init_control_store(char *fname) {
    FILE *uf;
    int i, j, idx;
    char line[200];
    printf("Loading Control Store from file: %s\n", fname);
    if ((uf = fopen(fname, "r")) == NULL) {
        printf("Error: Can't open micro-code file %s\n", fname); exit(-1);
    }
    for (i = 0; i < CONTROL_STORE_ROWS; i++) {
        if (fscanf(uf, "%[^\n]\n", line) == EOF) {
            printf("Error: Too few lines (%d) in %s\n", i, fname); exit(-1);
        }
        idx = 0;
        for (j = 0; j < CONTROL_STORE_BITS; j++) {
            if (line[idx] == '\0') { printf("Error: Too few bits at line %d\n", i); exit(-1); }
            if (line[idx] != '0' && line[idx] != '1') {
                printf("Error: Bad char at line %d bit %d\n", i, j); exit(-1);
            }
            CONTROL_STORE[i][j] = (line[idx++] == '1') ? 1 : 0;
        }
        if (line[idx] != '\0') printf("Warning: extra bits on line %d\n", i);
    }
    fclose(uf);
    printf("\n");
}
/***************************************************************/
/*                                                             */
/* Procedure : initialize                                      */
/*                                                             */
/* Purpose   : Load microprogram and machine language program  */
/*             and set up initial state of the machine.        */
/*                                                             */
/***************************************************************/
void initialize(char *ucode_fname, char *prog_fname, int num_prog_files) {
    int i;
    init_control_store(ucode_fname);
    init_memory();
    for (i = 0; i < num_prog_files; i++) {
        load_program(prog_fname);
        while (*prog_fname++ != '\0');
    }
    CURRENT_LATCHES.Z            = 1;
    CURRENT_LATCHES.STATE_NUMBER = INITIAL_STATE_NUMBER;
    memcpy(CURRENT_LATCHES.MICROINSTRUCTION,
           CONTROL_STORE[INITIAL_STATE_NUMBER],
           sizeof(int) * CONTROL_STORE_BITS);
    CURRENT_LATCHES.SSP = 0x3000;
    CURRENT_LATCHES.INT = 0;
    CURRENT_LATCHES.PSR = 0x8002;
    NEXT_LATCHES = CURRENT_LATCHES;
    RUN_BIT = TRUE;
}

//Simulation engine
void cycle();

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

void go_sim() 
{
    if (!RUN_BIT) { printf("Can't simulate, Simulator is halted\n\n"); return; }
    printf("Simulating...\n\n");
    while (CURRENT_LATCHES.PC != 0x0000) cycle();
    RUN_BIT = FALSE;
    printf("Simulator halted\n\n");
}

int main(int argc, char *argv[]) {
    FILE *dumpsim_file;
    char buf[20]; int start, stop, cycles;
    if (argc < 3) {
        printf("Error: usage: %s <ucode_file> <program_file> ...\n", argv[0]); exit(1);
    }
    printf("LC-3b Simulator\n\n");
    initialize(argv[1], argv[2], argc - 2);
    if ((dumpsim_file = fopen("dumpsim", "w")) == NULL) {
        printf("Error: Can't open dumpsim file\n"); exit(-1);
    }
    while (1) 
    {
        printf("LC-3b-SIM> ");
        scanf("%s", buf); printf("\n");
        switch (buf[0]) 
        {
            case 'G': case 'g': go_sim(); break;
            case 'M': case 'm': scanf("%i %i",&start,&stop); mdump(dumpsim_file,start,stop); break;
            case '?': help(); break;
            case 'Q': case 'q': printf("Bye.\n"); exit(0);
            case 'R': case 'r':
                if (buf[1]=='d'||buf[1]=='D') rdump(dumpsim_file);
                else { scanf("%d",&cycles); run(cycles); }
                break;
            default: printf("Invalid Command\n"); break;
        }
    }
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

static int signExtend(int num, int signbit) 
{
    if (num & (1 << signbit)) 
    {
        num <<= (8*(int)sizeof(int) - 1 - signbit);
        num >>= (8*(int)sizeof(int) - 1 - signbit);
    }
    return num;
}

/* shared address adder */
static int addr_adder(int *mi) 
{
    int op1, op2;
    op1 = GetADDR1MUX(mi)
          ? ((GetSR1MUX(mi)==1)
             ? CURRENT_LATCHES.REGS[(CURRENT_LATCHES.IR>>6)&7]
             : CURRENT_LATCHES.REGS[(CURRENT_LATCHES.IR>>9)&7])
          : CURRENT_LATCHES.PC;
    switch (GetADDR2MUX(mi)) 
    {
        case 1: op2 = signExtend(CURRENT_LATCHES.IR & 0x003F,  5); break;
        case 2: op2 = signExtend(CURRENT_LATCHES.IR & 0x01FF,  8); break;
        case 3: op2 = signExtend(CURRENT_LATCHES.IR & 0x07FF, 10); break;
        default: op2 = 0;
    }
    if (GetLSHF1(mi)) op2 <<= 1;
    return op1 + op2;
}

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
    int *mi = CURRENT_LATCHES.MICROINSTRUCTION;
    if (GetIRD(mi)) 
    {
        //printf("Decode\n");
        int inst = CURRENT_LATCHES.IR;
        NEXT_LATCHES.BEN = ((inst & 0x0800) && CURRENT_LATCHES.N) || ((inst & 0x0400) && CURRENT_LATCHES.Z) || ((inst & 0x0200) && CURRENT_LATCHES.P);
        NEXT_LATCHES.STATE_NUMBER = (inst >> 12) & 0x0F;
    } 
    else 
    {
        int j = GetJ(mi), cond = GetCOND(mi);
        NEXT_LATCHES.STATE_NUMBER = j;
        switch (cond) 
        {
            case 7: 
            if (CURRENT_LATCHES.EX & 1)      
            NEXT_LATCHES.STATE_NUMBER |= 0x20; 
            break;
            case 6: 
            if (CURRENT_LATCHES.EX & 1)       
            NEXT_LATCHES.STATE_NUMBER |= 0x10; 
            break;
            case 5: 
            if (CURRENT_LATCHES.PSR & 0x0080) 
            NEXT_LATCHES.STATE_NUMBER |= 0x10; 
            break;
            case 4: 
            if (CURRENT_LATCHES.INT) 
            { 
                NEXT_LATCHES.STATE_NUMBER |= 0x08; 
                NEXT_LATCHES.INT = 0; 
            } 
            break;
            case 3: 
            if (CURRENT_LATCHES.IR  & 0x0800) 
            NEXT_LATCHES.STATE_NUMBER |= 0x01; 
            break;
            case 2: 
            if (CURRENT_LATCHES.BEN)           
            NEXT_LATCHES.STATE_NUMBER |= 0x04; 
            break;
            case 1: 
            if (CURRENT_LATCHES.READY)         
            NEXT_LATCHES.STATE_NUMBER |= 0x02; 
            break;
        }
    }
    { int i; for (i=0;i<CONTROL_STORE_BITS;i++)
        NEXT_LATCHES.MICROINSTRUCTION[i] = CONTROL_STORE[NEXT_LATCHES.STATE_NUMBER][i]; }
}

static int MEMEN = 0;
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
    int *mi = CURRENT_LATCHES.MICROINSTRUCTION;
    if (!GetMIO_EN(mi)) return;
    if (++MEMEN == 4) 
    NEXT_LATCHES.READY = 1;  
    if (CURRENT_LATCHES.READY) 
    {
        int addr = CURRENT_LATCHES.MAR >> 1, byte = CURRENT_LATCHES.MAR & 1;
        //printf("%x\n", GetR_W(mi));
        if (GetR_W(mi)) 
        {
            //printf("write\n");
            if (GetDATA_SIZE(mi)) 
            {
                //printf("storing word in: %x\n", addr<<1);
                MEMORY[addr][0] = CURRENT_LATCHES.MDR & 0xFF;
                MEMORY[addr][1] = (CURRENT_LATCHES.MDR>>8) & 0xFF;
            } 
            else 
            {
                //printf("storing byte in: %x\n", (addr<<1)+byte);
                MEMORY[addr][byte] = CURRENT_LATCHES.MDR & 0xFF;
            }
        }
        NEXT_LATCHES.READY = 0; MEMEN = 0;
    }
}
/*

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

    if (CURRENT_LATCHES.MICROINSTRUCTION[SR1MUX0] == 0)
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
    if (CURRENT_LATCHES.MICROINSTRUCTION[SR1MUX0] == 0)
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
*/
static int active_gate = 0;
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
    int *mi = CURRENT_LATCHES.MICROINSTRUCTION;
    active_gate = 0;
    if (GetGATE_MARMUX(mi)) 
    active_gate = 0x001; 
    if (GetGATE_PC(mi)) 
    active_gate = 0x002;
    if (GetGATE_ALU(mi)) 
    active_gate = 0x004;  
    if (GetGATE_SHF(mi)) 
    active_gate = 0x008;  
    if (GetGATE_MDR(mi)) 
    active_gate = 0x010;  
    if (GetGATE_TEMP(mi))
    active_gate = 0x020;  
    if (GetGATE_PSR(mi))
    active_gate = 0x040;  
    if (GetGATE_PCM2(mi))
    active_gate = 0x080;  
    if (GetGATE_SPMUX(mi)) 
    active_gate = 0x100;  
    if (GetGATE_SSP(mi))
    active_gate = 0x200;  
    if (GetGATE_USP(mi))
    active_gate = 0x400;  
    if (GetGATE_Vector(mi))
     active_gate = 0x800;  
}

void drive_bus() 
{
    /* 
   * Datapath routine for driving the bus from one of the 5 possible 
   * tristate drivers. 
   */       
   //based on microinstructions you set your bus
   //set 0 worst case
    int *mi = CURRENT_LATCHES.MICROINSTRUCTION;
    switch (active_gate) 
    {
    case 0x000: BUS = 0; break;
    case 0x001:
        if (!GetMARMUX(mi)) 
        {  
            BUS = (CURRENT_LATCHES.IR & 0xFF) << 1; 
        }
        else
        {
            BUS = addr_adder(mi); 
        }
        break;
    case 0x002: BUS = CURRENT_LATCHES.PC; break;
    case 0x004: 
    {
        int aluk = GetALUK(mi), sr1mux = GetSR1MUX(mi);
        int si = (sr1mux==1) ? (CURRENT_LATCHES.IR>>6)&7
               : (sr1mux==2) ? 6
                              : (CURRENT_LATCHES.IR>>9)&7;
        if (aluk == 3) 
        { 
            BUS = Low16bits(CURRENT_LATCHES.REGS[si]); 
            break; 
        }
        int sv = (CURRENT_LATCHES.IR & 0x0020)
                 ? signExtend(CURRENT_LATCHES.IR & 0x1F, 4)
                 : CURRENT_LATCHES.REGS[CURRENT_LATCHES.IR & 7];
        BUS = (aluk==0) ? Low16bits(CURRENT_LATCHES.REGS[si]+sv)
            : (aluk==1) ? Low16bits(CURRENT_LATCHES.REGS[si]&sv)
                        : Low16bits(CURRENT_LATCHES.REGS[si]^sv);
        break; }
    case 0x008: 
    {
        int si = (GetSR1MUX(mi)==1) ? (CURRENT_LATCHES.IR>>6)&7 : (CURRENT_LATCHES.IR>>9)&7;
        int amt = CURRENT_LATCHES.IR & 0xF;
        BUS = (CURRENT_LATCHES.IR & 0x10)
              ? ((CURRENT_LATCHES.IR & 0x20)
                 ? Low16bits(signExtend(CURRENT_LATCHES.REGS[si],15) >> amt)
                 : Low16bits((unsigned)CURRENT_LATCHES.REGS[si] >> amt))
              : Low16bits(CURRENT_LATCHES.REGS[si] << amt);
        break; 
    }
    case 0x010:
        BUS = GetDATA_SIZE(mi) ? Low16bits(CURRENT_LATCHES.MDR)
                               : Low16bits(signExtend(CURRENT_LATCHES.MDR & 0xFF, 7));
        break;
    case 0x020: BUS = CURRENT_LATCHES.TEMP;     
    break;
    case 0x040: BUS = CURRENT_LATCHES.PSR;      
    break;
    case 0x080: BUS = CURRENT_LATCHES.PC - 2;   
    break;
    case 0x100:
        if (GetSR1MUX(mi) == 2) 
        {
            int v = signExtend(Low16bits(CURRENT_LATCHES.REGS[6]), 15);
            BUS = Low16bits(GetSPMUX(mi) ? v+2 : v-2);
        }
        break;
    case 0x200: BUS = CURRENT_LATCHES.SSP;      
    break;
    case 0x400: BUS = CURRENT_LATCHES.USP;      
    break;
    case 0x800: BUS = CURRENT_LATCHES.VECTOR;   
    break;
    }
}

static void set_cc(int result) 
{
    if (result < 0) 
    { 
        NEXT_LATCHES.N=1; 
        NEXT_LATCHES.Z=0; 
        NEXT_LATCHES.P=0; 
        NEXT_LATCHES.PSR=(NEXT_LATCHES.PSR&0x8000)|0x04; 
    }
    else if (result > 0) 
    { 
        NEXT_LATCHES.N=0; 
        NEXT_LATCHES.Z=0; 
        NEXT_LATCHES.P=1; 
        NEXT_LATCHES.PSR=(NEXT_LATCHES.PSR&0x8000)|0x01; 
    }
    else
    { 
        NEXT_LATCHES.N=0; 
        NEXT_LATCHES.Z=1; 
        NEXT_LATCHES.P=0; 
        NEXT_LATCHES.PSR=(NEXT_LATCHES.PSR&0x8000)|0x02; 
    }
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
    int *mi = CURRENT_LATCHES.MICROINSTRUCTION;
    if (GetLD_MAR(mi)) NEXT_LATCHES.MAR = Low16bits(BUS);
    if (GetLD_MDR(mi)) 
    {
        if (GetMIO_EN(mi)) 
        {
            if (CURRENT_LATCHES.READY) 
            {
                int addr=CURRENT_LATCHES.MAR>>1, byte=CURRENT_LATCHES.MAR&1;
                //printf("read\n");
                if (GetDATA_SIZE(mi)) 
                NEXT_LATCHES.MDR = (MEMORY[addr][0]&0xFF)|((MEMORY[addr][1]&0xFF)<<8); 
                else 
                NEXT_LATCHES.MDR = signExtend(MEMORY[addr][byte]&0xFF, 7); 
                NEXT_LATCHES.READY = 0; MEMEN = 0;
            }
        } else
        NEXT_LATCHES.MDR = GetDATA_SIZE(mi) ? Low16bits(BUS) : (BUS&0xFF); 
    }
    if (GetLD_IR(mi))  
    NEXT_LATCHES.IR = Low16bits(BUS);
    if (GetLD_REG(mi)) 
    {
        int dr = GetDRMUX(mi);
        if(dr==0) 
        NEXT_LATCHES.REGS[(CURRENT_LATCHES.IR>>9)&7] = Low16bits(BUS);
        else if (dr==1) 
        NEXT_LATCHES.REGS[7] = Low16bits(BUS);
        else            
        NEXT_LATCHES.REGS[6] = Low16bits(BUS);
    }
    if (GetLD_CC(mi))  
    set_cc(signExtend(Low16bits(BUS), 15));
    if (GetLD_PC(mi)) 
    {
        int pcmux = GetPCMUX(mi);
        if (pcmux==0) 
        NEXT_LATCHES.PC = CURRENT_LATCHES.PC+2; 
        else if (pcmux==1) 
        NEXT_LATCHES.PC = Low16bits(BUS);       
        else               
        NEXT_LATCHES.PC = addr_adder(mi);       
       
    }
    if (GetLD_TEMP(mi))  
    NEXT_LATCHES.TEMP = Low16bits(BUS);
    if (GetLD_PSR(mi))  
    { 
        NEXT_LATCHES.PSR = Low16bits(BUS); 
        NEXT_LATCHES.N=(BUS>>2)&1; 
        NEXT_LATCHES.Z=(BUS>>1)&1; 
        NEXT_LATCHES.P=BUS&1; 
    }
    if (GetLD_PRIV(mi))   
    NEXT_LATCHES.PSR &= 0x007F;
    if (GetLD_SavedSSP(mi) && GetSR1MUX(mi)==2) 
    NEXT_LATCHES.SSP = Low16bits(CURRENT_LATCHES.REGS[6]);
    if (GetLD_SaveUSP(mi) && GetSR1MUX(mi)==2) 
    NEXT_LATCHES.USP = Low16bits(CURRENT_LATCHES.REGS[6]);
    if (GetLD_EX(mi)) 
    {
        int ex = 0;
       // printf("PSR: %x\nMAR: %x\nCHK_ALIGN: %x\n", CURRENT_LATCHES.PSR, Low16bits(BUS), GetCHK_ALIGN(mi));
        if ((CURRENT_LATCHES.PSR & 0x8000) && (Low16bits(BUS) < 0x3000)) 
        ex = 3;
        else if ((Low16bits(BUS) & 1) && GetCHK_ALIGN(mi)) 
        ex = 1;
        NEXT_LATCHES.EX = ex; 
    } 
    else
    NEXT_LATCHES.EX = 0; 
    if (GetLD_EXCV(mi)) 
    {
        int src = GetEXCMUX(mi) ? 0 : CURRENT_LATCHES.EX;
        if (src==0) 
        NEXT_LATCHES.EXCV = 0x04;
        else if (src==1) 
        NEXT_LATCHES.EXCV = 0x03;
        else if (src==3) 
        NEXT_LATCHES.EXCV = 0x02;
    }
    if (GetLD_Vector(mi)) 
    {
        if (GetIEMUX(mi)) 
        {
            NEXT_LATCHES.VECTOR = (CURRENT_LATCHES.EXCV<<1)|0x0200; 
        }
        else              
        { 
            NEXT_LATCHES.VECTOR = (CURRENT_LATCHES.INTV<<1)|0x0200;  
        }
    }
}

void cycle() 
{
    eval_micro_sequencer();
    cycle_memory();
    eval_bus_drivers();
    drive_bus();
    latch_datapath_values();
    CURRENT_LATCHES = NEXT_LATCHES;
    CYCLE_COUNT++;
    if (CYCLE_COUNT == 299) 
    {
    NEXT_LATCHES.INT = 1; 
    NEXT_LATCHES.INTV = 0x01; 
}
}