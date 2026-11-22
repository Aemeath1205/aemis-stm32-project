#include "flash.h"
#include "log.h"
#include "string.h"


void Flash_Write(uint32_t addr, threshold_t *data)
{
    HAL_FLASH_Unlock();

    FLASH_EraseInitTypeDef erase_init;
    erase_init.TypeErase   = FLASH_TYPEERASE_PAGES;
    erase_init.PageAddress = addr;
    erase_init.NbPages     = 1;
    uint32_t page_error = 0;

    if(HAL_OK != HAL_FLASHEx_Erase(&erase_init, &page_error))
    {
        HAL_FLASH_Lock();
        LOG_DEBUG("Flash_Write: flashex erase failed");
        return;
    }

    uint16_t buf[4];
    buf[0] = data->temp_threshold;
    buf[1] = data->hum_threshold;
    buf[2] = data->mq2_threshold;
    buf[3] = data->fan_threshold;
    for(uint8_t i = 0; i < 4; i++)
    {
        if(HAL_OK != HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, addr + i*2, buf[i]))
        {
            HAL_FLASH_Lock();
            LOG_DEBUG("flash_write: flash program failed");
            return;
        }
    }

    HAL_FLASH_Lock();
}

void Flash_Read(uint32_t addr, threshold_t *data)
{
    memcpy(data, (void*)addr, sizeof(threshold_t));
}