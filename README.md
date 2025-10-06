# The Snake Game (Elma + Enviro)

## Project Overview
This project implements an enhanced version of the classic **Snake game**, built using the **Elma** and **Enviro** frameworks in C++.  
Two fruits are randomly generated on the map. The player controls the snake’s movement using **WASD** keys while avoiding red **killers**.  

- Eating a fruit increases your score by **+1** (displayed at the top-left corner).  
- Colliding with a killer resets your score and restarts the game.  
- The snake can also collide with walls, which requires careful maneuvering to escape.

---

## Enviro & Elma framework
**Enviro**

Enviro is an agent-based simulation framework for developing interactive and autonomous systems in C++.
It provides a 2D physics engine, message-passing system, and visual interface, making it ideal for building simulations that involve multiple agents interacting within an environment.
Enviro allows developers to easily define agents, control their behavior, handle collisions, and visualize the results in real time.

**Elma**

Elma is a C++ event loop and finite state machine (FSM) library that integrates seamlessly with Enviro.
It helps structure programs around time-driven events and state transitions, offering a clean, modular architecture for complex behaviors.
Elma is particularly suited for robotics, embedded systems, and real-time simulations where timing and control logic are critical.

---

## Key Challenges & Solutions

### nake Body Following Logic
Creating a multi-segment snake (head + body) required a design where each body segment follows the previous one smoothly.

**Challenges:**  
Initially, the snake was implemented as a single entity, causing stiff and unnatural movement.

**Solution:**  
Each segment was designed as an independent object with a **label** attribute:
- `label = 0` → snake head  
- `label = 1` → follows segment 0  
- `label = 2` → follows segment 1  
- and so on...

This allows smooth, realistic movement across all segments.  
The `label` value is stored in the `spec` variable and passed into `MyRobot` for control logic.

---

### Wall Collision Issue
Originally, when the head collided with a wall, the snake couldn’t move away because the body only followed forward motion.

**Solution:**  
The head shape was modified to be slightly rounded, enabling diagonal escape by pressing **A** or **D** while moving forward.  
This small design improvement greatly improved overall gameplay smoothness.

---

## Installation & Setup

### 1. Clone the Repository
```bash
git clone https://github.com/Yx-wang519/elma-enviro-snake.git
cd elma-enviro-snake
```

### 2. Launch with Enviro (Docker)
Make sure you have Enviro set up inside Docker.  
Then start the environment:

```bash
esm start
enviro
```

### 3. Open the Simulation
Go to [http://localhost](http://localhost) in your browser —  
you should see the Snake Game running 🎮

---

## How to Play

![Snake Game Screenshot](pic/screen.png)

- **WASD** keys → control movement  
- **Score** is shown in the top-left corner  
- **Yellow fruits** → +1 score  
- **Red killers** → restart the game  
- **Walls** → avoid or move diagonally to escape

⚠ **Tips:**
- Holding **W** makes the snake move faster (use with caution!).  
- Tap **W** lightly to control your speed and increase precision.  
- Release **W** to slow down when approaching a fruit.

---

## Frameworks Used
- **Enviro** – for world simulation, physics, and visualization  
- **Elma** – for event-driven architecture and behavior control  

---

