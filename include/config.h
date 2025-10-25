#include "pros/adi.hpp"
#include "pros/imu.hpp"
#include "pros/misc.hpp"
#include "pros/motor_group.hpp"
#include "pros/motors.hpp"

// controller
extern pros::Controller controller;

// motors
extern pros::Motor inOutRoller;
extern pros::Motor holdRoller;

// motor groups
extern pros::MotorGroup leftMotors;
extern pros::MotorGroup rightMotors;

// pneumatics
extern pros::adi::Pneumatics rake;
extern pros::adi::Pneumatics trapDoor;
extern pros::adi::Pneumatics lift;
extern pros::adi::Pneumatics stringMech;

// Inertial Sensor
extern pros::Imu imu;