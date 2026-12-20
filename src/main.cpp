#include "main.h"

// TODO: Set motor and sensor ports to match the robot before deploying.
pros::Controller controller(pros::E_CONTROLLER_MASTER);
pros::MotorGroup leftMotors({1, 2, 3}, pros::MotorGearset::blue);
pros::MotorGroup rightMotors({-4, -5, -6}, pros::MotorGearset::blue);
pros::Imu imu(7);

lemlib::Drivetrain drivetrain(&leftMotors, &rightMotors, 11.5,
                              lemlib::Omniwheel::NEW_4, 360, 2);
lemlib::ControllerSettings lateralController(10, 0, 3, 3, 1, 100, 3, 500, 20);
lemlib::ControllerSettings angularController(2, 0, 10, 3, 1, 100, 3, 500, 0);
lemlib::OdomSensors sensors(nullptr, nullptr, nullptr, nullptr, &imu);
lemlib::Chassis chassis(drivetrain, lateralController, angularController, sensors);

namespace {
// Set this to 1 or 2 to choose the autonomous routine used by autonomous().
// Slot 1 = Left auton; Slot 2 = Right auton.
constexpr int AUTON_SLOT = 1;
}

void initialize() {
    pros::lcd::initialize();
    chassis.calibrate();
    pros::lcd::print(0, "Paradox V2 ready");
}

void disabled() {}
void competition_initialize() {}

// Left auton (slot 1)
void leftAuton() {
    // TODO: Add the left-side autonomous route.
}

// Right auton (slot 2)
void rightAuton() {
    // TODO: Add the right-side autonomous route.
}

void autonomous() {
    if constexpr (AUTON_SLOT == 1) {
        leftAuton();
    } else if constexpr (AUTON_SLOT == 2) {
        rightAuton();
    }
}

// DRIVER TEST (slot 1)
void opcontrol() {
    while (true) {
        const int forward = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        const int turn = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
        chassis.arcade(forward, turn);
        pros::delay(10);
    }
}
