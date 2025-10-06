#ifndef __RECORD_AGENT__H
#define __RECORD_AGENT__H 

#include "enviro.h"
#include <string> 

using namespace enviro;

//A class that records the number of fruits collected.
class recordController : public Process, public AgentInterface {

    public:
    //Defines a controller for the record agent
    recordController() : Process(), AgentInterface() {}

    void init();
    void start();

    void update();
    void stop();
    int count = 0;
};


class record : public Agent {
    public:
    record(json spec, World& world);
    private:
    recordController c;
};

DECLARE_INTERFACE(record)

#endif