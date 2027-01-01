#include <stdint.h>
#include <stddef.h>

#include "FreeRTOS.h"
#include "task.h"

static void vTask1(void *pvParameters){

    volatile int a = 0;
    while(1){
        a = (a + 1) & (0xFFFFFF);
    }

}

static void vTask2(void *pvParameters){

    volatile int b = 0;
    while(1){
        b = (b + 1) % (0xFFFFFF);
    }
}

int sample_function_call(){

    int b = 20;
    int a = 10;
    int sum = a + b;
    return sum;
}

int startup_function() {

    // sample_function_call();

    BaseType_t result1 = xTaskCreate(vTask1 , "T1", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
    BaseType_t result2 = xTaskCreate(vTask2 , "T2", configMINIMAL_STACK_SIZE, NULL, 1, NULL);

#if 1
    portENABLE_INTERRUPTS();
    xPortStartScheduler();

#endif

#if 0

    if (result1 == pdPASS && result2 == pdPASS) {
        vTaskStartScheduler();
    }

#endif
    return 0;
}