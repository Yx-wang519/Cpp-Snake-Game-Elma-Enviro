#ifndef __FRUIT_AGENT__H
#define __FRUIT_AGENT__H 

#include "enviro.h"
#include <random>

using namespace enviro;

//A class that controls the fruit agent in the game.
class fruitController : public Process, public AgentInterface {

    public:
    //Defines a controller for the fruit agent
    fruitController() : Process(), AgentInterface() {}

    //The initialization function of the fruit controller. This function detects whether the fruit has colided with MyRobot, if yes, send an emit
    void init();
    void start();
    //The update method removes the fruit if the fruit has been collected by the robot. Then, it assigns a random
    //location for the fruit to spawn again. Checks are put into place so that fruits do not spawn within static blocks.
    void update();
    void stop();
    //Used to record whether robots have collided with a fruit.
    bool collided = false;
};

//The fruit class is defined where the physics of the agent and cooridination of various activities with the manager are done.
class fruit : public Agent {
    public:
    fruit(json spec, World& world);
    private:
    fruitController c;
};

DECLARE_INTERFACE(fruit)

#endif