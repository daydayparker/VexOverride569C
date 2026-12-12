#include "subsystem_headers/globals.hpp"
#include "pros/abstract_motor.hpp"
#include "pros/motor_group.hpp"
#include "pros/motors.hpp"

//CONTROLLER
pros::Controller controller(pros::E_CONTROLLER_MASTER);

//INERTIAL MEASUREMENT UNIT
pros::Imu inertialSensor(19);

//CLAW MOTOR
pros::Motor clawMotor(
    16,
    pros::v5::MotorGears::green,
    pros::v5::MotorUnits::degrees
);

//DRIVE MOTOR GROUPS
/*
{LEFTFRONT, LEFTBACK, RIGHTFRONT, RIGHTBACK}
{FRONT, BACK}
{FRONT, BACK}
*/
pros::MotorGroup allDriveMotorGroup(
    {-11, -13, 12, 15}, 
    pros::v5::MotorGears::blue, 
    pros::v5::MotorUnits::degrees
);
pros::MotorGroup leftDriveMotorGroup(
    {-11, -13}, 
    pros::v5::MotorGears::blue, 
    pros::v5::MotorUnits::degrees
);
pros::MotorGroup rightDriveMotorGroup(
    {12, 15}, 
    pros::v5::MotorGears::blue, 
    pros::v5::MotorUnits::degrees
);

//LIFT MOTOR GROUP
//{LEFT, RIGHT}
pros::MotorGroup liftMotorGroup(
    {-2, 4},
    pros::v5::MotorGears::green, 
    pros::v5::MotorUnits::degrees
);

//TOGGLER MOTOR
pros::MotorGroup togglerMotorGroup(
    {1, -3},
    pros::v5::MotorGears::blue,
    pros::v5::MotorUnits::degrees
);

//ROTATION SENSORS
pros::Rotation horizontalRotationSensor(-20);
pros::Rotation verticalRotationSensor(5);

//CONTROLLER SETTINGS
lemlib::ControllerSettings lateralController(16,
                                              0,
                                              160,
                                              0,
                                              0,
                                              0,
                                              0,
                                              0,
                                              0
);
lemlib::ControllerSettings angularController(4, // 4
                                              0,
                                              24, //25
                                              0,
                                              0,
                                              0,
                                              0,
                                              0,
                                              0
);

//DRIVETRAIN
lemlib::Drivetrain drivetrain(&leftDriveMotorGroup,
                              &rightDriveMotorGroup,
                              TRACK_WIDTH,
                              lemlib::Omniwheel::NEW_325,
                              DRIVETRAIN_RPM,
                              2
);

//TRACKING WHEELS
lemlib::TrackingWheel horizontalTrackingWheel(&horizontalRotationSensor,
                                              lemlib::Omniwheel::NEW_2,
                                              HORIZONTAL_TRACKING_WHEEL_OFFSET
);
lemlib::TrackingWheel verticalTrackingWheel(&verticalRotationSensor,
                                            lemlib::Omniwheel::NEW_2,
                                            VERTICAL_TRACKING_WHEEL_OFFSET
);

//SENSORS
lemlib::OdomSensors sensors(&verticalTrackingWheel,
                            nullptr,
                            &horizontalTrackingWheel,
                            nullptr,
                            &inertialSensor
);

//EXPO DRIVE CURVES
lemlib::ExpoDriveCurve throttleCurve(3,
                                     10,
                                     1.019
);
lemlib::ExpoDriveCurve steerCurve(3,
                                  10,
                                  1.019
);

//CHASSIS
lemlib::Chassis chassis(drivetrain,
                        lateralController,
                        angularController,
                        sensors,
                        &throttleCurve,
                        &steerCurve
);