#include <iostream>
#include "my_robot.h"
#include <cmath>

using namespace enviro;

// Implementation of MyRobot constructor
MyRobot::MyRobot(json spec, World& world) : Agent(spec, world) {
    c.set_spec(spec); // Pass spec to the controller
    add_process(c);
}

// Implementation of MyRobotController methods
void MyRobotController::init() {
    // Get the label information from spec
    std::string agent_label = spec["position"]["label"].get<std::string>();
    is_head = (agent_label == "0"); // Identify if this is the snake head
    
    // If it's the head, set up control logic
    if(is_head) {
        watch("keydown", [&](Event &e) {
            auto k = e.value()["key"].get<std::string>();
            if ( k == "w" ) {
                f = magnitude;
                is_moving = true;
                last_key_time = std::chrono::high_resolution_clock::now();
            } else if ( k == "s" ) {
                f = -magnitude;
                is_moving = true;
                last_key_time = std::chrono::high_resolution_clock::now();
            } else if ( k == "a" ) {
                tau = -magnitude_t;
                is_turning = true;
                last_key_time = std::chrono::high_resolution_clock::now();
            } else if ( k == "d" ) {
                tau = magnitude_t;
                is_turning = true;
                last_key_time = std::chrono::high_resolution_clock::now();
            }
        });
        
        watch("keyup", [&](Event &e) {
            auto k = e.value()["key"].get<std::string>();
            if ( k == "w" || k == "s" ) {
                f = 0;
                is_moving = false;
            } else if ( k == "a" ) {
                tau = 0;
                is_turning = false;
            } else if ( k == "d" ) {
                tau = 0;
                is_turning = false;
            }
        });

        notice_collisions_with("zombie", [&](Event &e) {
            teleport(0,0,0);
            emit(Event("restart game"));
            magnitude = 200;
        });
        
        notice_collisions_with("speedup", [&](Event &e) {
            magnitude += 100;
        });
        
        notice_collisions_with("slowdown", [&](Event &e) {
            magnitude -= 50;
        });
    } 
    // If not the head, set up following logic
    else {
        // Parse the label to get the ID
        int id = std::stoi(agent_label);
        follow_id = id - 1; // Follow the previous segment
        
        std::cout << "Robot segment " << id << " will follow segment " << follow_id << std::endl;
    }
}

void MyRobotController::start() {
    // In the non-head segment's start method, set a timer to find the target
    if (!is_head && follow_id >= 0) {
        // We will implement the target finding logic in the update method
        find_target = true;
    }
}

void MyRobotController::update() {
    if (is_head) {
        // Head's update logic
        auto current_time = std::chrono::high_resolution_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            current_time - last_key_time).count();
            
        // If no keyboard events for over 500ms but still turning, consider resetting the state
        if (elapsed > 500) {
            if (is_turning && tau != 0) {
                tau = 0;
                is_turning = false;
            }
            
            if (is_moving && f != 0) {
                f = 0;
                is_moving = false;
            }
        }
        
        // Additional safety check to ensure tau value is within reasonable range
        if (std::abs(tau) > magnitude_t * 1.5) {
            tau = 0;
            is_turning = false;
        }
        
        // Apply force to move the head
        apply_force(f, tau);
        
        // Emit an event so other segments can find it
        // This event contains the head's ID information
        emit(Event("segment_location", {{"id", "0"}, {"x", x()}, {"y", y()}, {"angle", angle()}}));
    } 
    else {
        // Non-head segment logic
        
        // If need to find target, set up event listening
        if (find_target && !target_found) {
            find_target = false;
            std::string target_id = std::to_string(follow_id);
            
            // Listen for all segments' position events
            watch("segment_location", [&, target_id](Event &e) {
                auto id = e.value()["id"].get<std::string>();
                if (id == target_id) {
                    target_x = e.value()["x"].get<double>();
                    target_y = e.value()["y"].get<double>();
                    target_angle = e.value()["angle"].get<double>();
                    target_found = true;
                }
            });
        }
        
        // If target is found, implement following behavior
        if (target_found) {
            // Emit your own position event to let subsequent segments follow
            emit(Event("segment_location", {{"id", std::to_string(follow_id + 1)}, {"x", x()}, {"y", y()}, {"angle", angle()}}));
            
            // Calculate distance to target
            double dx = target_x - x();
            double dy = target_y - y();
            double dist = sqrt(dx*dx + dy*dy);
            
            if (dist > follow_distance) {
                // Calculate new position, placing it at a fixed distance behind the target
                double new_x = target_x - follow_distance * cos(target_angle);
                double new_y = target_y - follow_distance * sin(target_angle);
                
                // Update position and angle
                teleport(new_x, new_y, target_angle);
            }
        }
    }
}

void MyRobotController::stop() {}