/**
  ****************************(C) COPYRIGHT 2024 Polarbear*************************
  * @file       usb_task.c/h
  * @brief      USB 视觉通信任务入口（统一走 sp_vision_protocol / pc_usb_link）
  ****************************(C) COPYRIGHT 2024 Polarbear*************************
  */

#include "usb_task.h"

#include "cmsis_os.h"
#include "pc_usb_link.h"
#include "robot_param.h"
#include "usb_device.h"

#define USB_TASK_CONTROL_TIME 1U

#if INCLUDE_uxTaskGetStackHighWaterMark
uint32_t usb_high_water;
#endif

void usb_task(void const * argument)
{
    (void)argument;

#if PC_LINK_ENABLE
    /* 视觉 USB CDC 独占协议（与大小 Yaw sp_vision_protocol 37B/43B 保持一致）。 */
    PcUsbInit();
    MX_USB_DEVICE_Init();
    while (1) {
        PcUsbTaskStep();
        vTaskDelay(USB_TASK_CONTROL_TIME);
#if INCLUDE_uxTaskGetStackHighWaterMark
        usb_high_water = uxTaskGetStackHighWaterMark(NULL);
#endif
    }
#else
    /* 关闭视觉链路时不初始化 USB CDC，避免发送已废弃的旧上位机协议。 */
    while (1) {
        vTaskDelay(USB_TASK_CONTROL_TIME);
    }
#endif
}
