#include <limits.h>
#include <assert.h>
#include <time.h>
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 600

#define COLOR_BLACK 0xFF000000
#define COLOR_WHITE 0xFFFFFFFF

#define GRUV_BOX_GREEN 0xFF7CC08E
#define GRUV_BOX_BLUE 0xFF888545
#define GRUV_BOX_YELLOW 0xFF2199D7
#define GRUV_BOX_RED 0xFF1D24CC

#define KANAGAWA_SAKURA_PINK 0xFF997ED2
#define KANAGAWA_SURIMI_ORANGE 0xFF66A0FF
#define KANAGAWA_RONIN_YELLOW 0xFF3B9EFF
#define KANAGAWA_AUTUMN_GREEN 0xFF6A9476
#define KANAGAWA_LOTUS_TEAL 0xFFA28C4E
#define KANAGAWA_LOTUS_BLUE 0xFFE0D7C7


#define SEED_COUNT 25
#define SEED_MARKER_RADIUS 4
#define SEED_MARKER_COLOR COLOR_BLACK

typedef struct {
  int x;
  int y;
} Point;

static uint32_t image[HEIGHT][WIDTH];
static Point seeds[SEED_COUNT];

uint32_t pallete[] = {
  GRUV_BOX_BLUE,
  GRUV_BOX_GREEN,
  GRUV_BOX_RED,
  GRUV_BOX_YELLOW,
  KANAGAWA_SAKURA_PINK,
  KANAGAWA_SURIMI_ORANGE
};

size_t pallete_count = 6;

void fill_image() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      image[y][x] = GRUV_BOX_RED;
    }
  }
}

void save_image(const char *file_path) {
  FILE *f = fopen(file_path, "wb");
  if (f == NULL) {
    fprintf(stderr, "ERROR: could write into file %s: %s\n", file_path,
      strerror(errno));
    exit(1);
  }
  fprintf(f, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      fprintf(f, "%u %u %u\n",
              (image[y][x]&0x0000FF)>>8*0,
              (image[y][x]&0x00FF00)>>8*1,
              (image[y][x]&0xFF0000)>>8*2);
    }
  }

  int ret = fclose(f);
  assert(ret == 0);
}

int sqr_dis(int x1, int y1, int x2, int y2) {
  int dx = x1 - x2;
  int dy = y1 - y2;
  return dx*dx + dy*dy;
}

void fill_circle(int cx, int cy, int radius, uint32_t color) {

  int x0 = cx - radius;
  int y0 = cy - radius;
  int x1 = cx + radius;
  int y1 = cy + radius;

  for (int x = x0; x < x1; ++x) {
    if (x > 0 && x < WIDTH) {
      for (int y = y0; y < y1; ++y) {
        if (y > 0 && y < HEIGHT) {
          if (sqr_dis(cx, cy, x, y) <= radius * radius) {
            image[y][x] = color;
          }
        }
      }
    }
  }
}

void mark_seeds() {
for (int i = 0; i < SEED_COUNT; i++) {
    fill_circle(seeds[i].x, seeds[i].y, SEED_MARKER_RADIUS, SEED_MARKER_COLOR);
  }
}

void generate_random_seeds() {
for (int i = 0; i < SEED_COUNT; i++) {
    seeds[i].x = rand()%WIDTH;
    seeds[i].y = rand()%HEIGHT;
  }
}

void render_voronoi() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      int dis = INT_MAX;
      for (int i = 0; i < SEED_COUNT; i++) {
        // printf("True\n");
        int dis2 = sqr_dis(x, y, seeds[i].x, seeds[i].y);

        if (dis2 < dis) {
          dis = dis2;
          image[y][x] = pallete[i%pallete_count];
        }
      }

    }
  }
}

int main() {
  srand(time(0));
  fill_image();
  generate_random_seeds();
  render_voronoi();
  mark_seeds();
  save_image("./image.ppm");

  return 0;
}
