#ifndef INTERPRETER_H
#define INTERPRETER_H

/*
    Macro definition
*/

#define MEM_SIZE 4096
#define STACK_SIZE 16
#define SCREEN_WIDE 64
#define SCREEN_TALL 32
#define NUM_REGISTERS 16
#define START_ADDRESS 0x200
#define SCALE 15

/*
    Header files needed by interpreter.c
*/

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/random.h>

/*
    Structure needed by interpreter.c
*/
typedef enum { MODERN, ORIGINAL } Type_shift_option;

typedef struct {
  uint8_t mem[MEM_SIZE];
  uint8_t delayTimer;
  uint8_t soundTimer;
  uint8_t sp;
  uint16_t pc;
  uint16_t stack[STACK_SIZE];
  Type_shift_option shift_option;
} Memory_ship8;

typedef struct {
  uint16_t I;
  uint8_t V[NUM_REGISTERS];
} Registers;

/*
    All function implemented by interpreter.c
*/

void mem_load(Memory_ship8 *m, const uint8_t *prog, size_t size);
void mem_dump(Memory_ship8 *m);
void mem_init(Memory_ship8 *m);
void decode_exec(Memory_ship8 *m, Registers *r,
                 bool display[SCREEN_TALL][SCREEN_WIDE], bool keypad[16],
                 uint16_t instr);
uint16_t fetch(Memory_ship8 *m);

#endif /* INTERPRETER_H */