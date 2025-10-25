#include "pros/motors.hpp"
class Rollers{
    private:
    pros::Motor roller1;
    pros::Motor roller2;
    pros::Motor roller3;

public:
    // Constructor
    Rollers(int port1, int port2, int port3) :
        roller1(port1, pros::MotorGearset::blue),
        roller2(port2, pros::MotorGearset::blue),
        roller3(port3, pros::MotorGearset::blue) {}

    // Control individual rollers
    void setFirstRoller(int velocity) {
        roller1.move_velocity(velocity);
    }

    void setSecondRoller(int velocity) {
        roller2.move_velocity(velocity);
    }

    void setThirdRoller(int velocity) {
        roller3.move_velocity(velocity);
    }

    // Control all rollers together
    void setAllRollers(int velocity) {
        roller1.move_velocity(velocity);
        roller2.move_velocity(velocity);
        roller3.move_velocity(velocity);
    }

    // Stop all rollers
    void stopAllRollers() {
        roller1.move_velocity(0);
        roller2.move_velocity(0);
        roller3.move_velocity(0);
    }
};