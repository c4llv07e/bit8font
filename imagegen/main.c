
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define OLIVEC_IMPLEMENTATION
#include "olive.c"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#define WIDTH (220)
#define HEIGHT (265)

uint32_t pixels[WIDTH*HEIGHT];

void
utf8_draw_char(Olivec_Canvas oc, char ch, int x, int y, int scale, uint32_t color) {
  for (int i = 0; i < 8; ++i) {
    int ry = y + i * scale;
    if ((ch>>(7-i))&1) {
      for (int dx = 0; dx < scale; ++dx) {
        for (int dy = 0; dy < scale; ++dy) {
          if (0 <= x + dx && x + dx < oc.width && 0 <= ry + dy && ry + dy < oc.height)
            OLIVEC_PIXEL(oc, x + dx, ry + dy) = color;
        }
      }
    }
  }
}

void
utf8_draw_string(Olivec_Canvas oc, const char *str, int x, int y, int scale, uint32_t color) {
  for (int i = 0; str[i] != '\0'; ++i) {
    utf8_draw_char(oc, str[i], x + i * scale, y, scale, color);
  }
}

int
main(void) {
  Olivec_Canvas oc = olivec_canvas(pixels, WIDTH, HEIGHT, WIDTH);

  olivec_fill(oc, 0xFFFFFFFF);

  for (int i = 'a'; i <= 'z'; ++i) {
    char buffer[0x2];
    int x = 45 * ((i - 'a') / 6);
    int y = 45 * ((i - 'a') % 6);
    sprintf(buffer, "%c", i);
    if (i % 2 == 0)
      olivec_rect(oc, x, y, 40, 40, 0xFFFFEEAA);
    else
      olivec_rect(oc, x, y, 40, 40, 0xFFFFEEDD);
    olivec_text(oc, buffer, x + 5, y + 5, olivec_default_font, 5, 0xFFFFAA00);
    utf8_draw_char(oc, i, x + 35, y, 5, 0xFFFFAA00);
  }

  const char *file_path = "result.png";
  if (!stbi_write_png(file_path, WIDTH, HEIGHT, 4, pixels, sizeof(uint32_t)*WIDTH)) {
    fprintf(stderr, "ERROR: could not write %s\n", file_path);
    return 1;
  }
  return 0;
}
