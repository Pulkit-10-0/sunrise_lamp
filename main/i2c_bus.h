#pragma once

#include "driver/i2c_master.h"

void initializeI2C();

i2c_master_bus_handle_t getI2CBus();