# Paradox V2

VEX V5 PROS project scaffold using LemLib.

## Sections and slots

- **DRIVER TEST** — driver-control routine, slot 1 (`opcontrol()`)
- **Left auton** — autonomous routine, slot 1 (`leftAuton()`)
- **Right auton** — autonomous routine, slot 2 (`rightAuton()`)

Select the autonomous routine by setting `AUTON_SLOT` in `src/main.cpp` to `1` or `2`.

## Setup

This project uses the PROS V5 kernel 4.2.3 with LemLib 0.5.6 applied. The PROS CLI is available from the PROS integrated terminal in VS Code. Hardware ports and drivetrain measurements are placeholders and need to be matched to the robot before use.

```sh
pros c add-depot LemLib https://raw.githubusercontent.com/LemLib/LemLib/depot/stable.json
pros c apply LemLib@0.5.6
```

Before deploying, check the motor and IMU ports, drivetrain geometry, gearset, and motion settings in `src/main.cpp` against the robot.

## Driver controls

- Left stick Y drives forward and backward. Right stick X turns.
- L1 runs the cascade forward and L2 runs it backward. Y returns it to its initial position. Releasing manual controls applies hold braking.
- R1 runs the intake on port 3 at -12,000 mV. R2 runs it at +12,000 mV. Releasing both stops the intake.
- Drive and cascade commands use the full 12,000 mV range.
- The left drive uses 11, reversed 13, and 12. Right drive uses reversed 20, 18, and 19. Cascade uses 15 and reversed 17. The radio is on port 14.

The drivetrain geometry and gearing remain placeholders for future LemLib motion routines. No IMU has been assigned.

The driver test starts during initialization in its own task. V5 field disable can still inhibit motor output. The project builds a single binary for this test.

Drivetrain directions are reversed in `src/main.cpp`. The brain screen shows each drive motor’s reported RPM and temperature to help diagnose slow motors.
