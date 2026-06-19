#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <time.h>
#include <unistd.h>

typedef enum {
  COLOR_NONE = 0,

  COLOR_BLACK,
  COLOR_RED,
  COLOR_GREEN,
  COLOR_YELLOW,
  COLOR_BLUE,
  COLOR_MAGENTA,
  COLOR_CYAN,
  COLOR_WHITE,

  COLOR_BRIGHT_BLACK,
  COLOR_BRIGHT_RED,
  COLOR_BRIGHT_GREEN,
  COLOR_BRIGHT_YELLOW,
  COLOR_BRIGHT_BLUE,
  COLOR_BRIGHT_MAGENTA,
  COLOR_BRIGHT_CYAN,
  COLOR_BRIGHT_WHITE
} ansi_color_t;

typedef enum {
  MODE_RANDOM_UPDATE = 0,
  MODE_RAIN = 1,
  MODE_HEAVY_RAIN = 2,
  MODE_SPARKLE = 3
} effect_mode_t;

typedef struct {
  int head;
  int length;
} rain_column_t;

typedef struct {
  int head[4];
  int length[4];
} heavy_column_t;

static rain_column_t *g_rain = NULL;
static heavy_column_t *g_heavy = NULL;

const char *ansi_color(ansi_color_t color) {
  switch (color) {
  case COLOR_BLACK:
    return "\033[30m";
  case COLOR_RED:
    return "\033[31m";
  case COLOR_GREEN:
    return "\033[32m";
  case COLOR_YELLOW:
    return "\033[33m";
  case COLOR_BLUE:
    return "\033[34m";
  case COLOR_MAGENTA:
    return "\033[35m";
  case COLOR_CYAN:
    return "\033[36m";
  case COLOR_WHITE:
    return "\033[37m";

  case COLOR_BRIGHT_BLACK:
    return "\033[90m";
  case COLOR_BRIGHT_RED:
    return "\033[91m";
  case COLOR_BRIGHT_GREEN:
    return "\033[92m";
  case COLOR_BRIGHT_YELLOW:
    return "\033[93m";
  case COLOR_BRIGHT_BLUE:
    return "\033[94m";
  case COLOR_BRIGHT_MAGENTA:
    return "\033[95m";
  case COLOR_BRIGHT_CYAN:
    return "\033[96m";
  case COLOR_BRIGHT_WHITE:
    return "\033[97m";

  case COLOR_NONE:
  default:
    return "\033[0m";
  }
}

void cleanup(int sig) {
  (void)sig;

  free(g_rain);
  free(g_heavy);

  printf("\033[0m");
  printf("\033[?25h");
  printf("\033[?1049l");
  fflush(stdout);

  exit(0);
}

ansi_color_t parse_color(const char *s) {
  if (!s)
    return COLOR_WHITE;

  if (!strcasecmp(s, "black"))
    return COLOR_BLACK;
  if (!strcasecmp(s, "red"))
    return COLOR_RED;
  if (!strcasecmp(s, "green"))
    return COLOR_GREEN;
  if (!strcasecmp(s, "yellow"))
    return COLOR_YELLOW;
  if (!strcasecmp(s, "blue"))
    return COLOR_BLUE;
  if (!strcasecmp(s, "magenta"))
    return COLOR_MAGENTA;
  if (!strcasecmp(s, "cyan"))
    return COLOR_CYAN;
  if (!strcasecmp(s, "white"))
    return COLOR_WHITE;

  if (!strcasecmp(s, "bright black"))
    return COLOR_BRIGHT_BLACK;
  if (!strcasecmp(s, "bright red"))
    return COLOR_BRIGHT_RED;
  if (!strcasecmp(s, "bright green"))
    return COLOR_BRIGHT_GREEN;
  if (!strcasecmp(s, "bright yellow"))
    return COLOR_BRIGHT_YELLOW;
  if (!strcasecmp(s, "bright blue"))
    return COLOR_BRIGHT_BLUE;
  if (!strcasecmp(s, "bright magenta"))
    return COLOR_BRIGHT_MAGENTA;
  if (!strcasecmp(s, "bright cyan"))
    return COLOR_BRIGHT_CYAN;
  if (!strcasecmp(s, "bright white"))
    return COLOR_BRIGHT_WHITE;

  return COLOR_WHITE;
}

effect_mode_t parse_mode(const char *s) {
  if (!s)
    return MODE_RANDOM_UPDATE;

  if (!strcasecmp(s, "random"))
    return MODE_RANDOM_UPDATE;

  if (!strcasecmp(s, "rain"))
    return MODE_RAIN;

  if (!strcasecmp(s, "heavy rain"))
    return MODE_HEAVY_RAIN;

  if (!strcasecmp(s, "sparkle"))
    return MODE_SPARKLE;

  return MODE_RANDOM_UPDATE;
}

void print_help(const char *progname) {
  printf("Usage: %s [color] [bold] [mode]\n"
         "\n"
         "Random terminal visual effects.\n"
         "\n"
         "Arguments:\n"
         "  color    ANSI color number (default: 0)\n"
         "  bold     0 = normal, 1 = bold (default: 0)\n"
         "  mode     visual mode (default: 0)\n"
         "\n"
         "Colors:\n"
         "  black\n"
         "  red\n"
         "  green\n"
         "  yellow\n"
         "  blue\n"
         "  magenta\n"
         "  cyan\n"
         "  white\n"
         "  \"bright black\"\n"
         "  \"bright red\"\n"
         "  \"bright green\"\n"
         "  \"bright yellow\"\n"
         "  \"bright blue\"\n"
         "  \"bright magenta\"\n"
         "  \"bright cyan\"\n"
         "  \"bright white\"\n"
         "\n"
         "Modes:\n"
         "  random\n"
         "  rain\n"
         "  \"heavy rain\"\n"
         "  sparkle\n",
         progname);
}

static inline char random_ascii(void) { return (char)(32 + rand() % 95); }

void init_rain(int cols, int rows) {
  g_rain = calloc(cols, sizeof(*g_rain));

  for (int x = 0; x < cols; x++) {
    g_rain[x].head = rand() % rows;
    g_rain[x].length = 4 + rand() % 18;
  }
}

void init_heavy_rain(int cols, int rows) {
  g_heavy = calloc(cols, sizeof(*g_heavy));

  for (int x = 0; x < cols; x++) {
    for (int i = 0; i < 4; i++) {
      g_heavy[x].head[i] = rand() % rows;
      g_heavy[x].length[i] = 3 + rand() % 12;
    }
  }
}

void effect_random_update(int rows, int cols) {
  for (int i = 0; i < 4; i++) {

    int row = rand() % rows;

    printf("\033[%d;1H", row + 1);

    for (int col = 0; col < cols; col++)
      putchar(random_ascii());
  }
}

void effect_rain(int rows, int cols) {
  for (int x = 0; x < cols; x++) {

    int tail = g_rain[x].head - g_rain[x].length;

    if (tail >= 0) {
      printf("\033[%d;%dH ", tail + 1, x + 1);
    }

    if (g_rain[x].head < rows) {

      printf("\033[%d;%dH%c", g_rain[x].head + 1, x + 1, random_ascii());
    }

    g_rain[x].head++;

    if (g_rain[x].head - g_rain[x].length > rows) {
      g_rain[x].head = 0;
      g_rain[x].length = 4 + rand() % 18;
    }
  }
}

void effect_heavy_rain(int rows, int cols) {
  for (int x = 0; x < cols; x++) {

    for (int s = 0; s < 4; s++) {

      int tail = g_heavy[x].head[s] - g_heavy[x].length[s];

      if (tail >= 0) {
        printf("\033[%d;%dH ", tail + 1, x + 1);
      }

      if (g_heavy[x].head[s] < rows) {
        printf("\033[%d;%dH%c", g_heavy[x].head[s] + 1, x + 1, random_ascii());
      }

      g_heavy[x].head[s]++;

      if (g_heavy[x].head[s] - g_heavy[x].length[s] > rows) {
        g_heavy[x].head[s] = -(rand() % rows);
        g_heavy[x].length[s] = 3 + rand() % 12;
      }
    }
  }
}

void effect_sparkle(int rows, int cols) {
  for (int i = 0; i < 150; i++) {

    int x = rand() % cols;
    int y = rand() % rows;

    printf("\033[%d;%dH%c", y + 1, x + 1, random_ascii());
  }
}

int main(int argc, char **argv) {
  srand((unsigned int)time(NULL));

  if (argc >= 2 && (!strcmp(argv[1], "-h") || !strcmp(argv[1], "--help"))) {
    print_help(argv[0]);
    return 0;
  }

  if (!isatty(STDOUT_FILENO)) {
    fprintf(stderr, "run in terminal\n");
    return 1;
  }

  signal(SIGINT, cleanup);
  signal(SIGTERM, cleanup);

  ansi_color_t opt_color = COLOR_WHITE;
  int opt_bold = 0;
  effect_mode_t opt_mode = MODE_RANDOM_UPDATE;

  if (argc >= 2)
    opt_color = parse_color(argv[1]);

  if (argc >= 3)
    opt_bold = atoi(argv[2]) ? 1 : 0;

  if (argc >= 4)
    opt_mode = parse_mode(argv[3]);

  struct winsize w;

  if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) != 0) {
    perror("ioctl");
    return 1;
  }

  int draw_rows = w.ws_row - 1;
  int cols = w.ws_col;

  if (draw_rows < 1)
    draw_rows = 1;

  if (opt_mode == MODE_RAIN)
    init_rain(cols, draw_rows);

  if (opt_mode == MODE_HEAVY_RAIN)
    init_heavy_rain(cols, draw_rows);

  printf("\033[?1049h");
  printf("\033[?25l");
  printf("\033[H");

  printf("%s", ansi_color((ansi_color_t)opt_color));

  if (opt_bold)
    printf("\033[1m");

  fflush(stdout);

  const useconds_t frame_time = 16667;

  while (1) {

    switch (opt_mode) {

    case MODE_RANDOM_UPDATE:
      effect_random_update(draw_rows, cols);
      break;

    case MODE_RAIN:
      effect_rain(draw_rows, cols);
      break;

    case MODE_HEAVY_RAIN:
      effect_heavy_rain(draw_rows, cols);
      break;

    case MODE_SPARKLE:
      effect_sparkle(draw_rows, cols);
      break;

    default:
      effect_random_update(draw_rows, cols);
      break;
    }

    fflush(stdout);
    usleep(frame_time);
  }

  return 0;
}
