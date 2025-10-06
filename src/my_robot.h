#ifndef __MY_ROBOT_AGENT__H
#define __MY_ROBOT_AGENT__H
#include "enviro.h"
#include <thread>
#include <chrono>
using namespace enviro;
//A class that controls the pacman shaped robot in the game.
class MyRobotController : public Process, public AgentInterface {

    public:
    MyRobotController() : Process(), AgentInterface() {}
 // Add a method to set spec
    void set_spec(const json& robot_spec) {
    this->spec = robot_spec;
 }

 //Initialization of the robot controller. This functions watches user input from the "w", "a", "s", "d" keys of the keyboard.
    void init();
    void start();
 //Update function to apply the speed and rotation values previously specified whenever "w", "a", "s", "d" key on the
    void update();
    void stop();
 //f stores the speed to move and tau stores the magnitude and direction of rotation.
    double f = 0, tau = 0;
 //magnitude stores the magnitude of velocity to move.
    double magnitude = 30;
 //magnitude_t stores the magnitude of rotational velocity.
    double magnitude_t = 30;
 // Add status tracking variables
    bool is_turning = false; // Whether it's turning
    bool is_moving = false;  // Whether it's moving
    bool is_head = false;    // Whether it's the head
 // Following-related parameters
    int follow_id = -1;          // ID of the target to follow
    double follow_distance = 20; // Distance from the previous segment
 // Target search and tracking status
    bool find_target = false;    // Whether need to find target
    bool target_found = false;   // Whether target has been found
    double target_x = 0;         // Target x coordinate
    double target_y = 0;         // Target y coordinate
    double target_angle = 0;     // Target angle
 // Add time tracking
    std::chrono::time_point<std::chrono::high_resolution_clock> last_key_time = std::chrono::high_resolution_clock::now();
    private:
 // Store spec
    json spec;
};
//The MyRobot class is defined where the physics of the agent and cooridination of various activities with the manager are done.
//Also, the class acts as a container for processes.
class MyRobot : public Agent {
    public:
    MyRobot(json spec, World& world);
    private:
    MyRobotController c;
};
    DECLARE_INTERFACE(MyRobot)
#endif