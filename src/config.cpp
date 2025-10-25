#include "main.h"
#include "pros/abstract_motor.hpp"
#include "pros/adi.hpp"
#include "pros/motors.hpp"

// controller
pros::Controller controller(pros::E_CONTROLLER_MASTER);

// motors
pros::Motor inOutRoller(-14,pros::MotorGearset::blue);
pros::Motor holdRoller(-13,pros::MotorGearset::blue);

// pneumatics
pros::adi::Pneumatics stringMech('E', false);
pros::adi::Pneumatics rake('G', false);
pros::adi::Pneumatics lift('H', false);
pros::adi::Pneumatics trapDoor('F', false);

// Inertial Sensor
pros::Imu imu(10);