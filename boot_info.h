```c
#ifndef CANTOR_BOOT_INFO_H
#define CANTOR_BOOT_INFO_H

#include <stdint.h>

#define CANTOR_BOOT_INFO_MAGIC 0x43414E544F524F53ULL
#define CANTOR_BOOT_INFO_VERSION 1

typedef struct {
    uint64_t address;
    uint64_t width;
    uint64_t height;
    uint64_t pitch;
    uint16_t bpp;
    uint8_t memory_model;
    uint8_t red_mask_size;
    uint8_t red_mask_shift;
    uint8_t green_mask_size;
    uint8_t green_mask_shift;
    uint8_t blue_mask_size;
    uint8_t blue_mask_shift;
} CantorFramebufferInfo;

typedef struct {
    uint64_t magic;
    uint32_t version;
    uint32_t size;
    uint64_t flags;

    CantorFramebufferInfo framebuffer;
} CantorBootInfo;

#endif
```
