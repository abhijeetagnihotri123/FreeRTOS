#include <stdint.h>

/*

In linker script ENTRY command is used to specify the entry point of the program. The entry point is the address where the program starts executing after a reset or power-on. In this case, the entry point is set to the reset_handler function, which is defined in the startup.c file.
Mostly the entry point is set to the reset_handler function because it is responsible for initializing the system and preparing it for execution. The reset_handler function typically performs tasks such as setting up the stack pointer, initializing data sections, and calling the main function of the program.
*/

extern int startup_function(void); // Forward declaration of main function
extern void xPortSysTickHandler(void);
extern void xPortPendSVHandler(void);
extern void vPortSVCHandler(void);


extern uint32_t _etext; // End of text section (in flash)
extern uint32_t _sdata_vma;
extern uint32_t _edata_vma;
extern uint32_t _sdata_lma;
extern uint32_t _sbss;
extern uint32_t _ebss;
extern uint32_t __stack_start__;

#define SRAM_START 0x20000000
#define SRAM_SIZE  (128 * 1024) // 128 KB
#define SRAM_END   ((SRAM_START) + (SRAM_SIZE))

#define STACK_START SRAM_END

void default_handler(void) __attribute__((section(".random")));

void reset_handler(void) __attribute__((section(".random")));
void NMI_Handler(void) __attribute__((section(".random")));
void HardFault_Handler(void) __attribute__((section(".random")));
void MemManage_Handler(void) __attribute__((section(".random")));
void BusFault_Handler(void) __attribute__((section(".random")));
void UsageFault_Handler(void) __attribute__((section(".random")));
void SVC_Handler(void) __attribute__((section(".random")));
void DebugMon_Handler(void) __attribute__((section(".random")));
void PendSV_Handler(void) __attribute__((section(".random")));
void SysTick_Handler(void) __attribute__((section(".random")));

uint32_t vector_table[] __attribute__((section(".isr_vector"))) = {
    [0] = (uint32_t)&__stack_start__, // Initial Stack Pointer
    [1] = (uint32_t)reset_handler, // Reset Handler
    [2] = (uint32_t)NMI_Handler, // NMI Handler
    [3] = (uint32_t)HardFault_Handler, // Hard Fault Handler
    [4] = (uint32_t)MemManage_Handler, // Memory Management Fault Handler
    [5] = (uint32_t)BusFault_Handler, // Bus Fault Handler
    [6] = (uint32_t)UsageFault_Handler, // Usage Fault Handler
    [7] = 0, // Reserved
    [8] = 0, // Reserved
    [9] = 0, // Reserved
    [10] = 0, // Reserved
    [11] = (uint32_t)vPortSVCHandler, // SVCall Handler
    [12] = (uint32_t)DebugMon_Handler, // Debug Monitor Handler
    [13] = 0, // Reserved
    [14] = (uint32_t)xPortPendSVHandler, // PendSV Handler
    [15] = (uint32_t)xPortSysTickHandler, // SysTick Handler
};

void default_handler(void){
    //will implement the default handler code here
    while(1);
}

void NMI_Handler(void){
    //will implement the default handler code here
    while(1);
}

void HardFault_Handler(void){
    //will implement the default handler code here
    while(1);
}

void MemManage_Handler(void){
    //will implement the default handler code here
    while(1);
}

void BusFault_Handler(void){
    //will implement the default handler code here
    while(1);
}

void UsageFault_Handler(void){
    //will implement the default handler code here
    while(1);
}

void SVC_Handler(void){
    //will implement the default handler code here
    while(1);
}

void DebugMon_Handler(void){
    //will implement the default handler code here
    while(1);
}

void PendSV_Handler(void){
    //will implement the default handler code here
    while(1);
}

void SysTick_Handler(void){
    //will implement the default handler code here
    while(1);
}


void reset_handler(void){

    // copy from flash to SRAM
    // Implement the code to copy data from flash to SRAM here
    // call main function and boot the application

    uint8_t *pSrc = (uint8_t *)&_sdata_lma; // Source address in flash
    uint8_t *pDest_start = (uint8_t *)&_sdata_vma; // Destination start address in SRAM
    uint8_t *pDest_end = (uint8_t *)&_edata_vma; // Destination end address in SRAM

    while(pDest_start < pDest_end){
        *pDest_start++ = *pSrc++;
    }

    pDest_start = (uint8_t*)&_sbss; // Destination start address in SRAM
    pDest_end = (uint8_t*)&_ebss; // Destination end address

    while(pDest_start < pDest_end){
        *pDest_start++ = 0;
    }

    startup_function();

    while(1){
        __asm volatile("nop");
    }

}