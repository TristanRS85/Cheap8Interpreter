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

/*
    Header files needed by interpreter.c
*/

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
    Structure needed by interpreter.c
*/

typedef struct {
  uint8_t mem[MEM_SIZE];
  uint8_t delayTimer;
  uint8_t soundTimer;
  uint8_t sp;
  uint16_t pc;
  uint16_t stack[STACK_SIZE];
} Memory_ship8;

typedef struct {
  uint16_t I;
  uint8_t V[NUM_REGISTERS];
} Registers;

typedef struct {
  bool screen[SCREEN_TALL][SCREEN_WIDE];
} Screen_t;

/*
    All function implemented by interpreter.c
*/

void mem_load(Memory_ship8 *m, const uint8_t *prog, size_t size);
void mem_dump(Memory_ship8 *m);
void mem_init(Memory_ship8 *m);

#endif /* INTERPRETER_H */