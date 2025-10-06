#include <iostream>
#include "killer.h"

namespace
{
    using namespace enviro;

    // Implementation of MovingForward class methods
    void MovingForward::entry(const Event &e) {}

    void MovingForward::during()
    {
        track_velocity(6, 0);
        if (sensor_value(0) < 40)
        {
            emit(Event(tick_name));
        }
    }

    void MovingForward::exit(const Event &e) {}

    void MovingForward::set_tick_name(std::string s) { tick_name = s; }

    // Implementation of Rotating class methods
    void Rotating::entry(const Event &e) { rate = rand() % 2 == 0 ? 2 : -2; }

    void Rotating::during()
    {
        track_velocity(0, rate);
        if (sensor_value(0) > 140)
        {
            emit(Event(tick_name));
        }
    }

    void Rotating::exit(const Event &e) {}

    void Rotating::set_tick_name(std::string s) { tick_name = s; }

    // Implementation of killerController class methods
    killerController::killerController() : StateMachine()
    {
        set_initial(moving_forward);
        tick_name = "tick_" + std::to_string(rand() % 1000); 
        add_transition(tick_name, moving_forward, rotating);
        add_transition(tick_name, rotating, moving_forward);
        moving_forward.set_tick_name(tick_name);
        rotating.set_tick_name(tick_name);
    }

    void killerController::update()
    {
        damp_movement();
        if (rand() % 100 <= 5)
        {
            emit(Event("tick"));
        }
        StateMachine::update();
    }

    // Implementation of killerReset class methods
    void killerReset::init() {
        x = position().x;
        y = position().y;
        t = angle();

        watch("restart game", [&](Event& e)  {
            teleport(x, y, t);
        });
    }

    void killerReset::start() {}
    void killerReset::update() {}
    void killerReset::stop() {}

    // Implementation of killer class constructor
    killer::killer(json spec, World &world) : Agent(spec, world)
    {
        add_process(wc);
        add_process(zr);
    }
}