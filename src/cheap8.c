#include "cheap8.h"

const uint8_t IBM_LOGO_ROM[] = {
    0x00, 0xe0, 0xa2, 0x2a, 0x60, 0x0c, 0x61, 0x08, 0xd0, 0x1f, 0x70, 0x09,
    0xa2, 0x39, 0xd0, 0x1f, 0xa2, 0x48, 0x70, 0x08, 0xd0, 0x1f, 0x70, 0x04,
    0xa2, 0x57, 0xd0, 0x1f, 0x70, 0x08, 0xa2, 0x66, 0xd0, 0x1f, 0x70, 0x08,
    0xa2, 0x75, 0xd0, 0x1f, 0x12, 0x28, 0xff, 0x00, 0xff, 0x00, 0x3c, 0x00,
    0x3c, 0x00, 0x3c, 0x00, 0x3c, 0x00, 0xff, 0x00, 0xff, 0xff, 0x00, 0xff,
    0x00, 0x38, 0x00, 0x3f, 0x00, 0x3f, 0x00, 0x38, 0x00, 0xff, 0x00, 0xff,
    0x80, 0x00, 0xe0, 0x00, 0xe0, 0x00, 0x80, 0x00, 0x80, 0x00, 0xe0, 0x00,
    0xe0, 0x00, 0x80, 0xf8, 0x00, 0xfc, 0x00, 0x3e, 0x00, 0x3f, 0x00, 0x3b,
    0x00, 0x39, 0x00, 0xf8, 0x00, 0xf8, 0x03, 0x00, 0x07, 0x00, 0x0f, 0x00,
    0xbf, 0x00, 0xfb, 0x00, 0xf3, 0x00, 0xe3, 0x00, 0x43, 0xe0, 0x00, 0xe0,
    0x00, 0x80, 0x00, 0x80, 0x00, 0x80, 0x00, 0x80, 0x00, 0xe0, 0x00, 0xe0,
};

void Chip8_Cycle(Memory_ship8 *mem, Registers *regs,
                 bool display[SCREEN_TALL][SCREEN_WIDE], bool keypad[16]) {
  decode_exec(mem, regs, display, keypad, fetch(mem));
}

long mem_load_file(Memory_ship8 *m, const char *path) {
  FILE *f = fopen(path, "rb"); // "rb" : mode binaire
  if (!f) {
    perror(path);
    return -1;
  }

  size_t max = MEM_SIZE - 0x200; // 3584 octets max
  size_t n = fread(&m->mem[0x200], 1, max, f);

  if (ferror(f)) {
    perror("fread");
    fclose(f);
    return -1;
  }

  if (n == max && fgetc(f) != EOF) {
    fprintf(stderr, "ROM too large (max %zu octets)\n", max);
    fclose(f);
    return -1;
  }

  fclose(f);
  return (long)n;
}

void RenderDisplay(SDL_Renderer *renderer,
                   bool display[SCREEN_TALL][SCREEN_WIDE]) {
  SDL_SetRenderDrawColor(renderer, 15, 15, 15, 255);
  SDL_RenderClear(renderer);

  // 2. Set the "ON" color (1 = White)
  SDL_SetRenderDrawColor(renderer, 240, 240, 240, 255);

  SDL_Rect pixelRect = {0, 0, SCALE, SCALE};

  for (int y = 0; y < SCREEN_TALL; y++) {
    for (int x = 0; x < SCREEN_WIDE; x++) {
      if (display[y][x] != false) {
        pixelRect.x = x * SCALE;
        pixelRect.y = y * SCALE;
        SDL_RenderFillRect(renderer, &pixelRect);
      }
    }
  }
}

static void audio_callback(void *userdata, Uint8 *stream, int len) {
  BeepState *b = (BeepState *)userdata;
  int16_t *out = (int16_t *)stream;
  int samples = len / sizeof(int16_t);
  double step = BEEP_FREQ / AUDIO_RATE;

  for (int i = 0; i < samples; i++) {
    out[i] = (b->phase < 0.5) ? BEEP_VOLUME : -BEEP_VOLUME; // square wave
    b->phase += step;
    if (b->phase >= 1.0)
      b->phase -= 1.0;
  }
}

void update_keypad(bool keypad[16]) {
  const Uint8 *state = SDL_GetKeyboardState(NULL);
  for (int i = 0; i < 16; i++) {
    keypad[i] = state[KEYMAP[i]];
  }
}

int main(int argc, char **argv) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <rom.ch8>\n", argv[0]);
    return 1;
  }

  SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);

  BeepState beep = {0};

  SDL_AudioSpec want = {0}, have;
  want.freq = AUDIO_RATE;
  want.format = AUDIO_S16SYS;
  want.channels = 1;
  want.samples = 512;
  want.callback = audio_callback;
  want.userdata = &beep;

  SDL_AudioDeviceID audio = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
  if (audio == 0) {
    SDL_Log("Audio init failed: %s", SDL_GetError());
  }

  SDL_Window *window = SDL_CreateWindow(
      "Chip-8", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
      SCREEN_WIDE * SCALE, SCREEN_TALL * SCALE, SDL_WINDOW_SHOWN);
  SDL_Renderer *renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

  bool screen[SCREEN_TALL][SCREEN_WIDE] = {false};

  Memory_ship8 mem;
  Registers regs = {0};
  mem.shift_option = ORIGINAL;
  bool keypad[16] = {false};

  mem_init(&mem);

  if (mem_load_file(&mem, argv[1]) < 0) {
    SDL_Quit();
    return 1;
  }

  bool running = true;
  SDL_Event event;

  const double cpu_step = 1.0 / CPU_HZ;
  const double timer_step = 1.0 / TIMER_HZ;

  uint64_t perf_freq = SDL_GetPerformanceFrequency();
  uint64_t last_time = SDL_GetPerformanceCounter();

  double cpu_accumulator = 0.0;
  double timer_accumulator = 0.0;

  while (running) {
    uint64_t current_time = SDL_GetPerformanceCounter();
    double delta_time = (double)(current_time - last_time) / (double)perf_freq;
    last_time = current_time;

    if (delta_time > 0.25) {
      delta_time = 0.25;
    }

    cpu_accumulator += delta_time;
    timer_accumulator += delta_time;

    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        running = false;
      }
    }
    update_keypad(keypad);

    while (cpu_accumulator >= cpu_step) {
      Chip8_Cycle(&mem, &regs, screen, keypad);
      cpu_accumulator -= cpu_step;
    }

    while (timer_accumulator >= timer_step) {
      if (mem.delayTimer > 0) {
        mem.delayTimer--;
      }
      if (mem.soundTimer > 0) {
        mem.soundTimer--;
      }
      if (audio) {
        SDL_PauseAudioDevice(audio, mem.soundTimer == 0);
      }

      RenderDisplay(renderer, screen);
      SDL_RenderPresent(renderer);

      timer_accumulator -= timer_step;
    }

    SDL_Delay(1);
  }

  if (audio) {
    SDL_CloseAudioDevice(audio);
  }
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}