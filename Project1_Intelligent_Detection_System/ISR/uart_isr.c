#include "usart.h"
#include "gizwits_product.h"

extern uint8_t aRxBuffer;

void HAL_UART_RxCpltCallback(UART_HandleTypeDef*UartHandle)  
{  
    if(UartHandle->Instance == UART4)  
    {  
				gizPutData((uint8_t *)&aRxBuffer, 1);

        HAL_UART_Receive_IT(&huart4, (uint8_t *)&aRxBuffer, 1);//开启下一次接收中断  
    }  
}  
