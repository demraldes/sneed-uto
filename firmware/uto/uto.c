#include "uto.h"
/*
__attribute__((section(".noinit"))) static uint32_t reset_magic;
#define RESET_MAGIC 0xA5A55A5A

void keyboard_pre_init_kb(void) {
    if (reset_magic != RESET_MAGIC) {
        reset_magic = RESET_MAGIC;

        wait_ms(100);
        NVIC_SystemReset();
    }

    // second boot continues normally
    
    // Disable the PD peripheral, pins (PA8, PB15, PD0, PD2) are being used in the matrix:
    SYSCFG->CFGR1 |= SYSCFG_CFGR1_UCPD1_STROBE | SYSCFG_CFGR1_UCPD2_STROBE;

    // Call the corresponding _user() function (see https://docs.qmk.fm/#/custom_quantum_functions)
    keyboard_pre_init_user();
}

*/

void keyboard_pre_init_kb(void) {
    // Disable the PD peripheral, pins (PA8, PB15, PD0, PD2) are used in the matrix:
    SYSCFG->CFGR1 |= SYSCFG_CFGR1_UCPD1_STROBE | SYSCFG_CFGR1_UCPD2_STROBE;

    // Pulse USB D+ low to signal a hardware disconnect to the Mac PHY
    usbDisconnectBus(&USBD1);
    wait_ms(100);
    usbConnectBus(&USBD1);

    keyboard_pre_init_user();
}

/*
void early_hardware_init_post(void) {
    // Disable the PD peripheral, pins (PA8, PB15, PD0, PD2) are used in the matrix:
    SYSCFG->CFGR1 |= SYSCFG_CFGR1_UCPD1_STROBE | SYSCFG_CFGR1_UCPD2_STROBE;
 
}
*/