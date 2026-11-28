#include "main/cpp_interface.h"
#include "usart.h"
#include "tim.h"
#include "stm32f4xx.h"
#include <array>
#include <cstdint>

// std::array<uint8_t,1> ros2_rx_buffer;

uint8_t udb_rx_buffer[12];
uint8_t ros2_rx_buffer[39];

void cpp_main(void)
{
    //编码器定时器中断
    HAL_TIM_Base_Start_IT(&htim6);

    //开启蓝牙遥控器串口DMA接收中断
    // HAL_UART_Receive_DMA(&huart2,udb_rx_buffer,sizeof(udb_rx_buffer));
    HAL_UARTEx_ReceiveToIdle_DMA(&huart2, udb_rx_buffer, sizeof(udb_rx_buffer));
    //开启ROS2串口DMA接收中断
    // HAL_UART_Receive_DMA(&huart3,ros2_rx_buffer,sizeof(ros2_rx_buffer));
    HAL_UARTEx_ReceiveToIdle_DMA(&huart3, ros2_rx_buffer, sizeof(ros2_rx_buffer));

#if isRTOS == 0  // 裸机开发
    for (;;)
    {
    }
#endif
}
