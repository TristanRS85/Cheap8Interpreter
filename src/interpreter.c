#include "interpreter.h"
#include <stdbool.h>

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
  memset(m->mem, 0, MEM_SIZE);
  memcpy(&m->mem[FONT_START], FONT, sizeof(FONT));
  m->pc = 0x0200;
  m->delayTimer = 0;
  m->soundTimer = 0;
}

void clear_screen(bool display[SCREEN_TALL][SCREEN_WIDE]) {
  for (int i = 0; i < SCREEN_TALL; i++) {
    for (int j = 0; j < SCREEN_WIDE; j++) {
      display[i][j] = false;
    }
  }
}

void decode_exec(Memory_ship8 *m, Registers *r,
                 bool display[SCREEN_TALL][SCREEN_WIDE], bool keypad[16],
                 uint16_t instr) {
  uint8_t type = (instr & 0xF000) >> 12;
  uint8_t X = (instr & 0x0F00) >> 8;
  uint8_t Y = (instr & 0x00F0) >> 4;
  uint8_t N = instr & 0x000F;
  uint8_t NN = instr & 0x00FF;
  uint16_t NNN = instr & 0x0FFF;

  switch (type) {
  case 0x0000:
    switch (NNN) {
    case 0x00EE: // Return
      m->pc = pop(m);
      break;
    case 0x00E0: // Clear screen
      clear_screen(display);
      break;
    }
    break;
  case 0x0001: // Jump
    m->pc = NNN;
    break;
  case 0x0002: // Call subroutine
    push(m, m->pc);
    m->pc = NNN;
    break;
  case 0x0003: // Skip if VX = NN
    if (r->V[X] == NN) {
      m->pc += 2;
    }
    break;
  case 0x0004: // Skip if VX != NN
    if (r->V[X] != NN) {
      m->pc += 2;
    }
    break;
  case 0x0005: // Skip if VX = VY
    if (r->V[X] == r->V[Y]) {
      m->pc += 2;
    }
    break;
  case 0x0006: // Set VX to NN
    r->V[X] = NN;
    break;
  case 0x0007: // Add NN to VX
    r->V[X] = r->V[X] + NN;
    break;
  case 0x0008: // Logical and arithmetic instructions
    switch (N) {
    case 0x0000: // Set VX to VY
      r->V[X] = r->V[Y];
      break;
    case 0x0001: // VX = bitwise OR of VX and VY
      r->V[X] |= r->V[Y];
      break;
    case 0x0002: // VX = bitwise OR of VX and VY
      r->V[X] &= r->V[Y];
      break;
    case 0x0003: // VX = bitwise OR of VX and VY
      r->V[X] ^= r->V[Y];
      break;
    case 0x0004: // Add VY to VX (affect the carry flag)
      int res = r->V[X] + r->V[Y];
      r->V[X] += r->V[Y];
      if (res > 255) {
        r->V[0xF] = 1;
      } else {
        r->V[0xF] = 0;
      }
      break;
    case 0x0005: // Sets VX to the result of VX - VY
      if (r->V[X] >= r->V[Y]) {
        r->V[0xF] = 1;
      } else {
        r->V[0xF] = 0;
      }
      r->V[X] = r->V[X] - r->V[Y];
      break;
    case 0x0006: // Shift 1 bit to the right
      if (m->shift_option == ORIGINAL) {
        r->V[X] = r->V[Y];
      }
      bool VF = (r->V[X] & 0x0001) == 1;
      r->V[X] = r->V[X] >> 1;
      if (VF) {
        r->V[0xF] = 1;
      } else {
        r->V[0xF] = 0;
      }
      break;
    case 0x0007: // Sets VX to the result of VY - VX
      if (r->V[Y] >= r->V[X]) {
        r->V[0xF] = 1;
      } else {
        r->V[0xF] = 0;
      }
      r->V[X] = r->V[Y] - r->V[X];
      break;
    case 0x000E: // Shift 1 bit to the left
      if (m->shift_option == ORIGINAL) {
        r->V[X] = r->V[Y];
      }
      bool VF2 = (r->V[X] & 0x0080) != 0;
      r->V[X] = r->V[X] << 1;
      if (VF) {
        r->V[0xF] = 1;
      } else {
        r->V[0xF] = 0;
      }
      break;
    }
    break;
  case 0x0009: // Skip if VX != VY
    if (r->V[X] != r->V[Y]) {
      m->pc += 2;
    }
    break;
  case 0x000A: // Sets the index register I to the value NNN
    r->I = NNN;
    break;
  case 0x000B: // Jump to the address NNN plus the value in the register V0
    m->pc = NNN + r->V[0];
    break;
  case 0x000C:
    uint8_t rand;
    getrandom(&rand, 1, 0);
    r->V[X] = rand & NN;
    break;
  case 0x000D:
    uint8_t x0 = r->V[X] % SCREEN_WIDE;
    uint8_t y0 = r->V[Y] % SCREEN_TALL;
    r->V[0xF] = 0;

    for (int i = 0; i < N; i++) {
      int NY = y0 + i;
      if (NY >= SCREEN_TALL)
        break;

      uint8_t byte = m->mem[r->I + i];

      for (int bit = 0; bit < 8; bit++) {
        int NX = x0 + bit;
        if (NX >= SCREEN_WIDE)
          break;

        if (byte & (0x80 >> bit)) {
          if (display[NY][NX])
            r->V[0xF] = 1;
          display[NY][NX] ^= true;
        }
      }
    }
    break;
  case 0x000E:
    switch (NN) {
    case 0x009E: // Skip one instruction if the key corresponding to the value
                 // in VX is pressed
      if (keypad[r->V[X]]) {
        m->pc += 2;
      }
      break;
    case 0x00A1: // Skips if the key corresponding to the value in VX is not
                 // pressed
      if (!keypad[r->V[X]]) {
        m->pc += 2;
      }
      break;
    }
    break;
  case 0x000F:
    switch (NN) {
    case 0x0007: // Sets VX to the current value of the delay timer
      r->V[X] = m->delayTimer;
      break;
    case 0x0015: // Sets the delay timer to the value in VX
      m->delayTimer = r->V[X];
      break;
    case 0x0018: // Sets the sound timer to the value in VX
      m->soundTimer = r->V[X];
      break;
    case 0x001E: // Register I will get the value in VX added to it
      int res = r->V[X] + r->I;
      r->I += r->V[X];
      if (res > 255) {
        r->V[0xF] = 1;
      } else {
        r->V[0xF] = 0;
      }
      break;
    case 0x000A: // Block execution if no key is pressed if a key is pressed put
                 // its value to VX
      bool is_pressed = false;
      uint8_t key = 0x0;
      for (int i = 0; i < 16; i++) {
        if (keypad[i]) {
          is_pressed = true;
          r->V[X] = i;
          break;
        }
      }
      if (!is_pressed) {
        m->pc -= 2;
      }
      break;
    case 0x0029: // I is set to the address of the hexadecimal character in VX
      r->I = FONT_START + (r->V[X] & 0x0F) * 5;
      break;
    case 0x0033: // Hundreds, dozens, unity from VX to I, I+1, I+2
      uint8_t value = r->V[X];
      m->mem[(r->I + 0) % MEM_SIZE] = value / 100;
      m->mem[(r->I + 1) % MEM_SIZE] = (value / 10) % 10;
      m->mem[(r->I + 2) % MEM_SIZE] = value % 10;
      break;
    case 0x55: // Store V0..VX in memory starting from I
      for (int i = 0; i <= X; i++) {
        m->mem[(r->I + i) % MEM_SIZE] = r->V[i];
      }
      r->I += X + 1;
      break;

    case 0x65: // Load V0..VX from memory starting from I
      for (int i = 0; i <= X; i++) {
        r->V[i] = m->mem[(r->I + i) % MEM_SIZE];
      }
      r->I += X + 1;
      break;
    }
    break;
  }
}
