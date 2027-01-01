#include <stdint.h>
#include <stddef.h>

#include "FreeRTOS.h"
#include "task.h"


int sample_function_call(){

    int b = 20;
    int a = 10;
    int sum = a + b;
    return sum;
}

int startup_function() {

    // sample_function_call();
    vTaskStartScheduler();

    return 0;
}