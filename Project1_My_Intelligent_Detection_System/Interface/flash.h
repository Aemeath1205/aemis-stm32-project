#pragma once

#include "stdint.h"
#include "menu.h"        /* threshold_t */

/* 阈值保存地址（最后一页 2KB 之外，避开程序区） */
#define THRESHOLD_FLASH_ADDR    0x807F800UL

void Flash_Write(uint32_t addr, threshold_t *data);
void Flash_Read(uint32_t addr, threshold_t *data);
