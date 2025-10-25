#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/misc.h"
#include "pros/motors.h"
#include <sys/_intsup.h>

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
    pros::lcd::initialize(); // initialize brain screen
    chassis.calibrate(); // calibrate sensors

    // the default rate is 50. however, if you need to change the rate, you
    // can do the following.
    // lemlib::bufferedStdout().setRate(...);
    // If you use bluetooth or a wired connection, you will want to have a rate of 10ms

    // for more information on how the formatting for the loggers
    // works, refer to the fmtlib docs

    // thread to for brain screen and position logging
    pros::Task screenTask([&]() {
        while (true) {
            // print robot location to the brain screen
            pros::lcd::print(0, "X: %f", chassis.getPose().x); // x
            pros::lcd::print(1, "Y: %f", chassis.getPose().y); // y
            pros::lcd::print(2, "Theta: %f", chassis.getPose().theta); // heading
            // log position telemetry
            lemlib::telemetrySink()->info("Chassis pose: {}", chassis.getPose());
            // delay to save resources
            pros::delay(50);
        }
    });
}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {}

/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */


void moveDistance(double distance, double speed, double timeout){
	auto currentPose = chassis.getPose();
	auto x = currentPose.x;
	auto y = currentPose.y;
	chassis.moveToPoint(x,y + distance, timeout);
}
	
void autonomous() {
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_BRAKE);
	chassis.setPose(0,0,0);
	trapDoor.retract();
	stringMech.extend();
	inOutRoller.move_velocity(600);
	holdRoller.move_velocity(600);
	chassis.moveToPoint(0, 20, 1000);
	chassis.moveToPoint(-3, 42, 4000,{.maxSpeed = 40});
	chassis.waitUntilDone();
	rake.extend();
	pros::delay(1000);
	chassis.moveToPoint(-3, 43, 1000,{.maxSpeed = 40});
	chassis.moveToPoint(-3, 41, 1000,{.maxSpeed = 40});
	chassis.waitUntilDone();
	chassis.moveToPoint(0, 10, 4000,{.forwards = false});
	chassis.waitUntilDone();
	rake.retract();
	chassis.moveToPose(22.15, 25, 0, 3500,{.minSpeed = 25});
	inOutRoller.brake();
	holdRoller.brake();
	lift.extend();
	stringMech.retract();
	chassis.waitUntilDone();
	chassis.turnToHeading(0, 3000);
	chassis.waitUntilDone();
	chassis.setPose(23,25,0);
	chassis.moveToPoint(23, 44,3000);
	chassis.waitUntilDone();
	inOutRoller.move_velocity(600);
	holdRoller.move_velocity(600);


	// chassis.turnToHeading(90, 4000);
	// pros::delay(1000);
	// chassis.turnToHeading(270, 4000);
	// pros::delay(1000);
	// chassis.turnToHeading(180, 4000);
	// pros::delay(1000);
	// chassis.moveToPoint(0, 0, 4000);
	// pros::delay(1000);
}

/**
 * Runs the operator control code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the operator
 * control mode.
 *
 * If no competition control is connected, this function will run immediately
 * following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart the
 * task, not resume it from where it left off.
 */

enum driveType{
    arcade,
    tank
};

driveType currentDriveType = tank;

void opcontrol() {
	// controller
    // loop to continuously update motors
    while (true) {
        // get joystick positions
        int leftY = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        int rightX = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
        int rightY = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_Y);

        // move the chassis
		chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
        switch (currentDriveType) {
            case arcade:
                chassis.arcade(leftY, rightX);
                break;
            case tank:
                chassis.tank(leftY, rightY);
                break;
        }
        
        if (controller.get_digital_new_press(DIGITAL_Y)){
            if (currentDriveType == tank){
                currentDriveType = arcade;
            } else {
                currentDriveType = tank;
            }
		}
		
		if (controller.get_digital_new_press(DIGITAL_UP)){
			if (lift.is_extended()){
				lift.retract();
			} else{
				lift.extend();
			}
        } else if (controller.get_digital_new_press(DIGITAL_X)){
            if (rake.is_extended()){
				rake.retract();
            } else {
				rake.extend();
			}
        // } else if (controller.get_digital_new_press(DIGITAL_B)){
        //     if (trapDoor.is_extended()){
		// 		trapDoor.retract();
        //     } else {
		// 		trapDoor.extend();
        //     }
        } else if (controller.get_digital_new_press(DIGITAL_LEFT)){
			if (stringMech.is_extended()){
				stringMech.retract();
			} else{
				stringMech.extend();
			}
        }
		if (controller.get_digital(DIGITAL_L1)){
			stringMech.extend();
			inOutRoller.move_velocity(600);
			holdRoller.move_velocity(600);
        }
		else if (controller.get_digital(DIGITAL_L2)){
			inOutRoller.move_velocity(-600);
			holdRoller.move_velocity(-600);
        }
		else if (controller.get_digital(DIGITAL_R1)){
			lift.extend();
			inOutRoller.move_velocity(600);
			holdRoller.move_velocity(600);
        }
		else if (controller.get_digital(DIGITAL_R2)){
			lift.retract();
			inOutRoller.move_velocity(600);
			holdRoller.move_velocity(600);
        }
		else{
			inOutRoller.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
			holdRoller.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
			inOutRoller.brake();
			holdRoller.brake();
        }

        // delay to save resources
        pros::delay(10);
    }
}