#pragma once

#include "api.h"
#include "lemlib/api.hpp"

// PROS calls these callbacks using C linkage.
#ifdef __cplusplus
extern "C" {
#endif
void initialize();
void disabled();
void competition_initialize();
void autonomous();
void opcontrol();
#ifdef __cplusplus
}
#endif

// Autonomous slot assignments
void leftAuton();  // Slot 1
void rightAuton(); // Slot 2
