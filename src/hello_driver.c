#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/hwinfo.h>
#include <zephyr/logging/log.h>
#include "hello_driver.h"
#include <string.h>

LOG_MODULE_REGISTER(hello_driver, LOG_LEVEL_INF);

// Define the compatible string used in the device tree
#define DT_DRV_COMPAT my_company_hello_driver

// The driver's config structure
struct hello_driver_config {
    const char *message;
};

// Driver API implementation: print message
static int hello_driver_api_print_message(const struct device *dev)
{
    if (!device_is_ready(dev)) {
        return -ENODEV;
    }

    const struct hello_driver_config *cfg = dev->config;
    
    if (cfg->message == NULL) {
        LOG_ERR("No message configured for device %s", dev->name);
        return -EINVAL;
    }

    LOG_INF("[%s] %s", dev->name, cfg->message);
    return 0;
}

// Driver API structure
static const struct hello_driver_api hello_driver_api_funcs = {
    .print_message = hello_driver_api_print_message,
};

// The driver's init function, called by the kernel
static int hello_driver_init(const struct device *dev)
{
    const struct hello_driver_config *cfg = dev->config;
    LOG_INF("Initializing Hello Driver with message: %s", cfg->message);
    return 0;
}

// Macro to define and register the device
#define HELLO_DRIVER_INST(inst) \
    static const struct hello_driver_config hello_driver_cfg_##inst = { \
        .message = DT_INST_PROP(inst, message), \
    }; \
    DEVICE_DT_INST_DEFINE(inst, \
        hello_driver_init, \
        NULL, \
        NULL, \
        &hello_driver_cfg_##inst, \
        POST_KERNEL, \
        CONFIG_HELLO_DRIVER_INIT_PRIORITY, \
        &hello_driver_api_funcs);

// For each compatible node in the devicetree, instantiate a driver
DT_INST_FOREACH_STATUS_OKAY(HELLO_DRIVER_INST)
