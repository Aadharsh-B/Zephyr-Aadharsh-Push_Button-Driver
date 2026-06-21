#define DT_DRV_COMPAT aadharsh_push_btn

#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include "include/aadharsh_push_btn.h"

__syscall int aadharsh_push_btn_read(const struct aadharsh_push_btn_dt_spec *btn);

static inline int z_impl_aadharsh_push_btn_read(const struct aadharsh_push_btn_dt_spec* btn)
{
    const struct aadharsh_push_btn_driver_api* api = btn->port->api;
    return api->recieve_push_button_state(btn);
}

static int recieve_push_button_state(const struct aadharsh_push_btn_dt_spec *btn)
{
    struct gpio_dt_spec gpio = {
        .port = btn->port,
        .pin = btn->pin,
        .dt_flags = (gpio_dt_flags_t)btn->dt_flags
    };
    return gpio_pin_get_dt(&gpio);
}

static DEVICE_API(aadharsh, push_btn_driver_api) = {
	.recieve_push_button_state = recieve_push_button_state,
};


// initialization function for aadharsh push button driver : just test if everything is working fine
static int aadharsh_push_btn_init(const struct device *dev)
{
    struct aadharsh_push_btn_config *config = (struct aadharsh_push_btn_config *)dev->config;
    return 0;
}

#define AADHARSH_PUSH_BTN_DEFINE(inst)                                                  \
    static const struct aadharsh_push_btn_config aadharsh_push_btn_config_##inst = {    \
        .btn = GPIO_DT_SPEC_INST_GET(inst, gpios)                                       \
    };                                                                                  \
                                                                                        \
    DEVICE_DT_INST_DEFINE(inst,                                                         \
                  aadharsh_push_btn_init,                                               \
                  NULL,                                                                 \
                  NULL,                                                                 \
                  &aadharsh_push_btn_config_##inst,                                     \
                  POST_KERNEL,                                                          \
                  50,                                                                   \
                  &push_btn_driver_api);

DT_INST_FOREACH_STATUS_OKAY(AADHARSH_PUSH_BTN_DEFINE)
