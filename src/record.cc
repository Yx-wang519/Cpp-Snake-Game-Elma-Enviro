#include <iostream>
#include "record.h"

using namespace enviro;

// Implementation of recordController methods
void recordController::init() {
    watch("fruit collected", [&](Event &e) {
        count += 1;
    });
    watch("restart game", [&](Event &e) {
        count = 0;
    });
}

void recordController::start() {}

void recordController::update() {
    label("Fruit Collected: " + std::to_string(count) , 0, 0);
}

void recordController::stop() {}

// Implementation of record class constructor
record::record(json spec, World& world) : Agent(spec, world) {
    add_process(c);
}