#include "interpreter.h"
#include <stdint.h>
#include <stdio.h>

/*
  Pop and retrun the value at the top of the stack
*/
uint16_t pop(Memory_ship8 *m) {
  if (m->sp == 0) {
    fprintf(stderr, "ERROR: the stack is empty");
    exit(EXIT_FAILURE);
  }

  m->sp--;
  return m->stack[m->sp];
}

/*
  Push the value at the top of the stack
*/
void push(Memory_ship8 *m, uint16_t val) {
  if (m->sp >= STACK_SIZE) {
    fprintf(stderr, "ERROR: stack overflow");
    exit(EXIT_FAILURE);
  }

  m->stack[m->sp] = val;
  m->sp++;
}

/*
  Read one 2 bytes instruction from memory
*/
uint16_t fetch(Memory_ship8 *m) {
  uint16_t out = m->mem[m->pc];
  m->pc++;
  out = out << 8;
  out += m->mem[m->pc];
  m->pc++;
  return out;
}

void mem_load(Memory_ship8 *m, const uint8_t *prog, size_t size) {
  if (START_ADDRESS + size > MEM_SIZE) {
    return;
  }
  memcpy(&m->mem[START_ADDRESS], prog, size);
}

void mem_dump(Memory_ship8 *m) {
  for (int i = 0; i < MEM_SIZE; i++) {
    fprintf(stdout, "%x ", m->mem[i]);
  }
  fprintf(stdout, "\n");
}

void mem_init(Memory_ship8 *m) {
  for (int i = 0; i < MEM_SIZE; i++) {
    m->mem[i] = 0x00;
  }
}

void decode_exec(Memory_ship8 *m, Registers *r,
                 bool display[SCREEN_TALL][SCREEN_WIDE], uint16_t instr) {
  uint8_t type = instr >> 12;
  uint8_t X = (instr << 4) >> 12;
  uint8_t Y = (instr << 8) >> 12;
  uint8_t N = (instr & 0x000F);
  uint8_t NN = (instr & 0x00FF);
  uint8_t NNN = (instr & 0x0FFF);

  switch (type) {
  case 0x0000:
    break;
  case 0x0001:
    break;
  case 0x0002:
    break;
  case 0x0003:
    break;
  case 0x0004:
    break;
  case 0x0005:
    break;
  case 0x0006:
    break;
  case 0x0007:
    break;
  case 0x0008:
    break;
  case 0x0009:
    break;
  case 0x000A:
    break;
  case 0x000B:
    break;
  case 0x000C:
    break;
  case 0x000D:
    break;
  case 0x000E:
    break;
  case 0x000F:
    break;
  }
}
