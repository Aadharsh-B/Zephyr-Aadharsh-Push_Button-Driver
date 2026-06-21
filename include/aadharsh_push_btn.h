#ifndef AADHARSH_PUSH_BTN_H
#define AADHARSH_PUSH_BTN_H

#include <syscalls/aadharsh_push_btn.h>
#include <zephyr/toolchain/common.h>


struct aadharsh_push_btn_dt_spec {
    const struct device *port;
    uint8_t pin;
    uint16_t dt_flags;
};


typedef int (*aadharsh_push_btn_function_t)(const struct aadharsh_push_btn_dt_spec *btn);


// api structure for aadharsh push button driver
__subsystem struct aadharsh_push_btn_driver_api {
    aadharsh_push_btn_function_t recieve_push_button_state;
};


// configuration structure for aadharsh push button driver
struct aadharsh_push_btn_config {
    const struct aadharsh_push_btn_dt_spec btn;
};


#endif