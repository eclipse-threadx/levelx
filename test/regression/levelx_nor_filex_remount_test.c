/***************************************************************************
 * Copyright (c) 2026 Eclipse ThreadX contributors
 *
 * This program and the accompanying materials are made available under the
 * terms of the MIT License which is available at
 * https://opensource.org/licenses/MIT.
 *
 * SPDX-License-Identifier: MIT
 **************************************************************************/

#include "fx_api.h"
#include "lx_api.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(condition)                              \
    do                                                \
    {                                                 \
        if (!(condition))                             \
        {                                             \
            printf("Line %d: %s\n", __LINE__, #condition); \
            exit(1);                                  \
        }                                             \
    } while (0)
#define SECTOR_BYTES (LX_NOR_SECTOR_SIZE * sizeof(ULONG))

static FX_MEDIA media;
static FX_FILE file;
static ULONG cache[LX_NOR_SECTOR_SIZE];
static UCHAR expected[3 * SECTOR_BYTES + 17];
static UCHAR readback[sizeof(expected)];
static UCHAR replacement[32];

VOID _fx_nor_flash_simulator_driver(FX_MEDIA *media_ptr);
UINT _lx_nor_flash_simulator_erase_all(VOID);

static VOID open_media(VOID)
{
    CHECK(fx_media_open(&media, "NOR", _fx_nor_flash_simulator_driver, FX_NULL, cache, sizeof(cache)) == FX_SUCCESS);
}

static VOID test_remount(ULONG input)
{
    ULONG actual;
    ULONG i;

    LX_PARAMETER_NOT_USED(input);
    CHECK(_lx_nor_flash_simulator_erase_all() == LX_SUCCESS);
    CHECK(fx_media_format(&media, _fx_nor_flash_simulator_driver, FX_NULL, (UCHAR *)cache, sizeof(cache),
                          "NOR", 1, 32, 0, 120, SECTOR_BYTES, 1, 1, 1) == FX_SUCCESS);
    open_media();
    CHECK(fx_file_create(&media, "DATA.BIN") == FX_SUCCESS);
    CHECK(fx_file_open(&media, &file, "DATA.BIN", FX_OPEN_FOR_WRITE) == FX_SUCCESS);
    for (i = 0; i < sizeof(expected); i++)
    {
        expected[i] = (UCHAR)(i % 251);
    }
    CHECK(fx_file_write(&file, expected, sizeof(expected)) == FX_SUCCESS);
    memset(replacement, 0xa5, sizeof(replacement));
    CHECK(fx_file_seek(&file, SECTOR_BYTES - 7) == FX_SUCCESS);
    CHECK(fx_file_write(&file, replacement, sizeof(replacement)) == FX_SUCCESS);
    memcpy(expected + SECTOR_BYTES - 7, replacement, sizeof(replacement));
    CHECK(fx_file_close(&file) == FX_SUCCESS);
    CHECK(fx_media_close(&media) == FX_SUCCESS);

    open_media();
    CHECK(fx_file_open(&media, &file, "DATA.BIN", FX_OPEN_FOR_READ) == FX_SUCCESS);
    CHECK(fx_file_read(&file, readback, sizeof(readback), &actual) == FX_SUCCESS);
    CHECK(actual == sizeof(expected) && memcmp(readback, expected, sizeof(expected)) == 0);
    CHECK(fx_file_read(&file, readback, 1, &actual) == FX_END_OF_FILE && actual == 0);
    CHECK(fx_file_close(&file) == FX_SUCCESS);
    CHECK(fx_file_delete(&media, "DATA.BIN") == FX_SUCCESS);
    CHECK(fx_media_close(&media) == FX_SUCCESS);

    open_media();
    CHECK(fx_file_open(&media, &file, "DATA.BIN", FX_OPEN_FOR_READ) == FX_NOT_FOUND);
    CHECK(fx_media_close(&media) == FX_SUCCESS);
    exit(0);
}

#ifndef LX_STANDALONE_ENABLE
static TX_THREAD thread;
static ULONG stack[4096 / sizeof(ULONG)];

VOID tx_application_define(VOID *memory)
{
    LX_PARAMETER_NOT_USED(memory);
    lx_nor_flash_initialize();
    fx_system_initialize();
    CHECK(tx_thread_create(&thread, "NOR remount", test_remount, 0, stack, sizeof(stack),
                           1, 1, TX_NO_TIME_SLICE, TX_AUTO_START) == TX_SUCCESS);
}
#endif

int main(void)
{
#ifdef LX_STANDALONE_ENABLE
    lx_nor_flash_initialize();
    fx_system_initialize();
    test_remount(0);
#else
    tx_kernel_enter();
#endif
    return(1);
}
