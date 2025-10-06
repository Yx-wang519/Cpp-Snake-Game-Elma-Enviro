#include <iostream>
#include "fruit.h"

using namespace enviro;

// Implementation of fruitController methods
void fruitController::init() {
    notice_collisions_with("MyRobot", [&](Event &e) {        
        emit(Event("fruit collected"));
        collided = true;
    });
}

void fruitController::start() {}

void fruitController::update() {
    if(collided == true){
        remove_agent(id());
        collided = false;
        const int range_from_x  = -330;
        const int range_to_x    = 330;
        const int range_from_y  = -220;
        const int range_to_y    = 220;

        std::random_device rand_dev;
        std::mt19937  generator(rand_dev());
        std::uniform_int_distribution<int>  distr_x(range_from_x, range_to_x);
        std::uniform_int_distribution<int>  distr_y(range_from_y, range_to_y);
        int x = distr_x(generator);
        int y = distr_y(generator);
        while((x <= -70 && x >= -100 && y >= 0 && y <= 80) || 
              (x >= 70 && x <= 100 && y >= -80 && y <= 0) ||
              (x >= 320 && x <= 340 && y >= -40 && y <= 40) ||
              (x >= -340 && x <= -320 && y >= -40 && y <= 40) ||
              (x >= -250 && x <= 250 && y <= -140 && y >= -150) ||
              (x >= -250 && x <= 250 && y <= 150 && y >= 140)){
            x = distr_x(generator);
            y = distr_y(generator);
        }
        
        add_agent("fruit", x, y, 0, {{"fill", "yellow"}});
    }
}

void fruitController::stop() {}

// Implementation of fruit class constructor
fruit::fruit(json spec, World& world) : Agent(spec, world) {
    add_process(c);
}