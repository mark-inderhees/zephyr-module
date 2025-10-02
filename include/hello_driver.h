/*
 * Copyright (c) 2024 My Company
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef ZEPHYR_INCLUDE_DRIVERS_HELLO_DRIVER_H_
#define ZEPHYR_INCLUDE_DRIVERS_HELLO_DRIVER_H_

#include <zephyr/device.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Hello Driver APIs
 * @defgroup hello_driver_interface Hello Driver Interface
 * @since 1.0
 * @version 1.0.0
 * @{
 */

/**
 * @brief Hello driver API function to print the configured message
 *
 * @param dev Pointer to the device structure for the driver instance
 * 
 * @retval 0 On success
 * @retval -ENODEV Device not found or not ready
 */
typedef int (*hello_driver_print_message_t)(const struct device *dev);

/**
 * @brief Hello driver API structure
 */
struct hello_driver_api {
    hello_driver_print_message_t print_message;
};

/**
 * @brief Print the configured message using the hello driver
 *
 * @param dev Pointer to the device structure for the driver instance
 * 
 * @retval 0 On success
 * @retval -ENODEV Device not found or not ready
 * @retval -ENOSYS API not implemented
 */
__syscall int hello_driver_print_message(const struct device *dev);

static inline int z_impl_hello_driver_print_message(const struct device *dev)
{
    const struct hello_driver_api *api = 
        (const struct hello_driver_api *)dev->api;

    if (api == NULL || api->print_message == NULL) {
        return -ENOSYS;
    }

    return api->print_message(dev);
}

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#include <syscalls/hello_driver.h>

#endif /* ZEPHYR_INCLUDE_DRIVERS_HELLO_DRIVER_H_ */
