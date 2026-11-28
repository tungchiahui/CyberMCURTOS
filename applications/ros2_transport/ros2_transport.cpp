#include "ros2_transport/ros2_transport.hpp"
#include "cmsis_os.h"
#include <array>
#include "mg513/mg513_gmr500ppr.hpp"
#include "stm32f4xx_hal_uart.h"
#include "wire_protocol/protocol.hpp"
#include "usart.h"

extern osSemaphoreId_t MOTOR_ROS2_SemapHandle;

wire_protocol::CallbackProtocol protocol_;

std::array<uint8_t,1> ros2_rx_buffer;

extern "C"
void ros2_serial_task(void *argument)
{
    //开启ROS2串口DMA接收中断
    // HAL_UART_Receive_DMA(&huart3,ros2_rx_buffer,sizeof(ros2_rx_buffer));
    HAL_UARTEx_ReceiveToIdle_DMA(&huart3, ros2_rx_buffer.data(), ros2_rx_buffer.size());

    uint32_t PreviousWakeTime = osKernelGetTickCount();

    for(;;)
    {
        // 获取信号量
        osSemaphoreAcquire(MOTOR_ROS2_SemapHandle, osWaitForever);

        // 发送时，返回拥有字节的定长 std::array。
        auto tx = protocol_.pack(0x01, 
            mg513_gmr500ppr_motor[0].encoder.motor_data.motor_speed, 
            mg513_gmr500ppr_motor[1].encoder.motor_data.motor_speed, 
            mg513_gmr500ppr_motor[2].encoder.motor_data.motor_speed, 
            mg513_gmr500ppr_motor[3].encoder.motor_data.motor_speed);
        
        // 发送
        if(HAL_UART_Transmit_DMA(&huart3, tx.data(), tx.size()) != HAL_OK)
        {
            return;
        }

        //每4ms发一次
		PreviousWakeTime += 4;
		osDelayUntil(PreviousWakeTime);
    }
}
