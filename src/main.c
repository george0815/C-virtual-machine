#include <stdint.h>
#include <stdio.h>

uint8_t PC = 0x00; // 8 bit program counter
int16_t SP = -1;   // Stack pointer, signed because -1 is empty

// General purpose registers
uint8_t X;
uint8_t Y;

uint8_t STACK[256] = {0}; // Init stack as all 0s

// ISA,
typedef enum {

  PSH, // Push to stack
  ADD, // Pop top 2 values on stack and
  POP, // Pop off stack and print
  LDX, // Load X register
  LDY, // Load Y register
  JAM  // Stop program

} ISA;

// Example program, 5 + 6 then print
const uint8_t PRG[] = {PSH, 5, PSH, 6, ADD, POP, JAM};

// Fetch instruction and increment PC
int FTCH() { return PRG[PC++]; }

// Push to stack and inc stack pointer
void PUSH_STK(uint8_t val) {
  if (SP == 255) // uint16_t's max value is around 32,000, but I'm just setting
                 // the size to 255
    return;      // Return early if stack is full
  SP++;
  STACK[SP] = val;
}

// Pop from stack and dec stack pointer
uint8_t POP_STK() {
  if (SP == -1)
    return 0; // Return early if stack is empty
  uint8_t val = STACK[SP];
  SP--;
  return val;
}

// Load X register
void LDX_INSTR(uint8_t val) { X = val; }

// Load Y register
void LDY_INSTR(uint8_t val) { Y = val; }

// Add instruction
void ADD_INSTR() {

  int a = POP_STK();
  int b = POP_STK();
  uint8_t result = (uint8_t)a + (uint8_t)b;
  PUSH_STK(result);
  printf("ADD RESULT: %d: ", result);
}

// Switch statement for each instruction
void EVAL(uint8_t instr) {

  switch (instr) {

  case PSH:
    PUSH_STK(FTCH());
    break;
  case ADD:
    ADD_INSTR();
    break;
  case POP:
    POP_STK();
    break;
  case LDX:
    LDX_INSTR(FTCH());
    break;
  case LDY:
    LDY_INSTR(FTCH());
    break;

    break;
  }
}

int main() {

  while (PRG[PC] != JAM) {
    EVAL(FTCH());
  }
}
