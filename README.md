# MECH2636 Assignment 3b — Team 4: The Classy Colonoscopy

Digital appendix website for Team 4's magnetic capsule robotic-arm navigation system, built for Assignment 3b of MECH2636 Design and Manufacture 2 (School of Mechanical Engineering, University of Leeds).

**Live site:** https://yecheng-wang.com/MECH2636-A3b-Team4/

## Contents

- `index.html` — the website: 3D design walk-around, trajectory simulation videos, interpolation methodology, bill of materials, and the full code appendix.
- `assets/` — videos, images, the MATLAB trajectory generator (`v4_Global_Constant_Step_Size.m`) and the exported trajectory spreadsheets.
- `run/` — the Arduino sketches deployed on the physical rig for the final competition (Yecheng WANG):
  - `run_SUCCESSFUL.ino` — the final competition code; the assessed, scored run (581-point trajectory).
  - `run-2fast.ino` — a post-success attempt at a faster run time using a coarser 438-point trajectory and a shorter step delay; it did not complete successfully and is archived for reference.

> **Note:** keep the two sketches in separate folders when compiling — the Arduino IDE builds every `.ino` in a folder together, which causes duplicate pin-definition errors.

## Workflow

The MATLAB script solves the inverse kinematics (elbow-down) over the 87 colon waypoints, resamples the path at a constant step size for a constant-velocity profile, and exports motor step targets to Excel. These targets are pasted into the Arduino sketch, which drives the two stepper motors through the trajectory on the physical rig.
