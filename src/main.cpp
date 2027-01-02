#include "main.h"

#include <algorithm>
#include <cmath>

pros::Controller controller(pros::E_CONTROLLER_MASTER);
// All drivetrain directions reversed for the latest robot configuration.
// Left: bottom 11, middle 13, top 12. Right: bottom 20, middle 18, top 19.
pros::MotorGroup leftMotors({-11, -13, -12});
pros::MotorGroup rightMotors({20, 18, 19});
// Port 17 is reversed so both cascade motors move together.
pros::MotorGroup cascade({15, -17}, pros::MotorGearset::blue);
pros::Motor intake(3);
pros::Motor extraMotor(1, pros::MotorGearset::green);
// V5 radio is connected to port 14 and detected by the brain automatically.

lemlib::Drivetrain drivetrain(&leftMotors, &rightMotors, 11.5,
                              lemlib::Omniwheel::NEW_4, 200, 2);
lemlib::ControllerSettings lateralController(10, 0, 3, 3, 1, 100, 3, 500, 20);
lemlib::ControllerSettings angularController(2, 0, 10, 3, 1, 100, 3, 500, 0);
// Add an IMU and measured drivetrain geometry when available.
lemlib::OdomSensors sensors(nullptr, nullptr, nullptr, nullptr, nullptr);
lemlib::Chassis chassis(drivetrain, lateralController, angularController, sensors);

namespace {
// Set this to 1 or 2 to choose the autonomous routine used by autonomous().
// Slot 1 = Left auton; Slot 2 = Right auton.
constexpr int AUTON_SLOT = 1;
}

void driverTest();

void initialize() {
    pros::lcd::initialize();
    leftMotors.set_voltage_limit_all(12000);
    rightMotors.set_voltage_limit_all(12000);
    cascade.set_voltage_limit_all(12000);
    intake.set_voltage_limit(12000);
    extraMotor.set_voltage_limit(12000);
    extraMotor.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
    extraMotor.brake();
    intake.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    cascade.set_encoder_units_all(pros::MotorUnits::degrees);
    // Port 1 is independent and is never tared with the cascade.
    cascade.tare_position_all();
    intake.brake();
    cascade.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
    leftMotors.move_voltage(0);
    rightMotors.move_voltage(0);
    cascade.brake();
    pros::lcd::print(0, "Paradox V2 driver test");
    static pros::Task driverTask(driverTest, "Driver Test");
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

// Start the driver test during initialization, without competition mode.
void driverTest() {
    unsigned int lastDisplay = 0;
    while (true) {
        // Split arcade: left stick drives forward, right stick turns.
        const int forward = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        const int turn = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
        int left = forward + turn;
        int right = forward - turn;
        const int peak = std::max(std::abs(left), std::abs(right));
        if (peak > 127) {
            left = left * 127 / peak;
            right = right * 127 / peak;
        }
        leftMotors.move_voltage(left * 12000 / 127);
        rightMotors.move_voltage(right * 12000 / 127);

        // L1 runs forward. L2 runs in reverse only while above the startup zero.
        const bool cascadeUp = controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1);
        const bool cascadeDown = controller.get_digital(pros::E_CONTROLLER_DIGITAL_L2);
        if (cascadeUp) {
            cascade.move_velocity(600);
        } else if (cascadeDown) {
            cascade.move_velocity(-600);
        } else {
            cascade.brake();
        }

        // Match the 22050X intake controls at full voltage.
        if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
            intake.move_voltage(-12000);
        } else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
            intake.move_voltage(12000);
        } else {
            intake.brake();
        }
        // Port 1 runs forward with B and reverse with the down arrow.
        if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_B)) {
            extraMotor.move_velocity(-200);
        } else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_DOWN)) {
            extraMotor.move_velocity(200);
        } else {
            extraMotor.brake();
        }
        // Show each motor separately to help identify a slow or missing motor.
        if (pros::millis() - lastDisplay >= 250) {
            lastDisplay = pros::millis();
            const int leftPorts[] = {11, 13, 12};
            const int rightPorts[] = {20, 18, 19};
            for (int i = 0; i < 3; ++i) {
                pros::lcd::print(i + 1, "L%d %.0f rpm %.0f C", leftPorts[i],
                                leftMotors.get_actual_velocity(i), leftMotors.get_temperature(i));
                pros::lcd::print(i + 4, "R%d %.0f rpm %.0f C", rightPorts[i],
                                rightMotors.get_actual_velocity(i), rightMotors.get_temperature(i));
            }
        }
        pros::delay(10);
    }
}

// The driver test runs in its own task.
void opcontrol() {}
