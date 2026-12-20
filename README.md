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
