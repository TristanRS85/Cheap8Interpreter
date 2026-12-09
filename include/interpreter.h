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
#define FONT_START 0x050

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

static const uint8_t FONT[80] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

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