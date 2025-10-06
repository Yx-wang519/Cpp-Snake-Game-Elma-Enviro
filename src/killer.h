#ifndef __KILLER_AGENT__H
#define __KILLER_AGENT__H 

#include <string>
#include <math.h>
#include "enviro.h"

namespace
{
    using namespace enviro;

    //A class that represents the state of "MovingForward". This state basically tells the killer agent to move forward or backwards.
    class MovingForward : public State, public AgentInterface
    {
    public:
        void entry(const Event &e);
        
        void during();
        
        void exit(const Event &e);
        
        //Used to set unique tick name for each transition.
        void set_tick_name(std::string s);
        std::string tick_name;
    };

    //A class that represents the state of "Rotating". This state basically tells the killer rotate its direction.
    class Rotating : public State, public AgentInterface
    {
    public:
        //The entry function defines the rate and direction that the killer should rotate.
        void entry(const Event &e);

        void during();
        
        void exit(const Event &e);

        //Stores rate of which the killer will rotate.
        double rate;
        
        //Used to set unique tick name for each transition.
        void set_tick_name(std::string s);
        std::string tick_name;
    };

    //A controller that acts as a statemachine which helps the killer agent transition between the "MovingForward" and "Rotating" states.
    class killerController : public StateMachine, public AgentInterface
    {
    public:
        //Sets the intial state of the state maachine, define transitions.
        killerController();
        
        void update();

        //Defining an object of MovingForward class
        MovingForward moving_forward;
        //Defining an object of rotating class
        Rotating rotating;
        //Variable used to store the name of each transition.
        std::string tick_name;
    };

    //Class used take care of when the robot collides with a killer. When this occurs, the game starts over.
    class killerReset: public Process, public AgentInterface {
    public:
        killerReset() : Process(), AgentInterface() {}

        //Initialization function used to store the initial position of the robot and set the position of the robot to its initial position
        //when the game restarts(when the robot collides with a killer).
        void init();
        void start();
        void update();
        void stop();
        double x, y, t;
    };

    //The killer class is defined where the physics of the agent and cooridination of various activities with the manager are done.
    //Also, the class acts as a container for processes. Note that the killerReset process zr is added to to this class in order to
    //take care of game restarts
    class killer : public Agent
    {
    public:
        killer(json spec, World &world);

        killerController wc;
        killerReset zr;
    };

    DECLARE_INTERFACE(killer);
}

#endif