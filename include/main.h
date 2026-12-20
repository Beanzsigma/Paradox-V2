#pragma once

#include "api.h"
#include "lemlib/api.hpp"

void initialize();
void disabled();
void competition_initialize();
void autonomous();
void opcontrol();

// Autonomous slot assignments
void leftAuton();  // Slot 1
void rightAuton(); // Slot 2
