#include <zephyr/logging/log.h>
#include <hello_world_module.h>

LOG_MODULE_REGISTER(hello_world_module, LOG_LEVEL_INF);

void hello_world_module_print(void)
{
    LOG_INF("Hello from my custom Zephyr module!");
}
