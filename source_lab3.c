#include "xparameters.h"
#include "xgpio.h"
#include "xil_printf.h"
#include "xstatus.h"
#include "sleep.h"

#define GPIO_DEVICE_ID  XPAR_AXI_GPIO_0_DEVICE_ID
#define LED_CHANNEL     1

XGpio Gpio;

int main()
{
    int Status;

    xil_printf("AXI GPIO LED Test Start\r\n");

    Status = XGpio_Initialize(&Gpio, GPIO_DEVICE_ID);
    if (Status != XST_SUCCESS) {
        xil_printf("GPIO Initialization Failed\r\n");
        return XST_FAILURE;
    }

    // 0x00 nghĩa là cấu hình 8 chân LED là output
    XGpio_SetDataDirection(&Gpio, LED_CHANNEL, 0x00);

    while (1) {
        // LED sáng xen kẽ: 10101010
        XGpio_DiscreteWrite(&Gpio, LED_CHANNEL, 0xAA);
        sleep(1);

        // LED đảo lại: 01010101
        XGpio_DiscreteWrite(&Gpio, LED_CHANNEL, 0x55);
        sleep(1);

        // Tất cả LED sáng
        XGpio_DiscreteWrite(&Gpio, LED_CHANNEL, 0xFF);
        sleep(1);

        // Tất cả LED tắt
        XGpio_DiscreteWrite(&Gpio, LED_CHANNEL, 0x00);
        sleep(1);
    }

    return 0;
}