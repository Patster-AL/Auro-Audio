AuroAudio Interactive Jukebox

Project status: Sprint 1 — under active development.
AuroAudio is an interactive, embedded music jukebox built around an ESP32. It combines music playback, note creation, a piano-tiles-style game, and a music quiz in one physical device. Users interact with the system through buttons and receive feedback through the built-in display, LEDs, and buzzer.

This repository contains the source code, hardware documentation, and project material developed by Group 3 for the Applied Computer Science programme at The Hague University of Applied Sciences (THUAS).

Project goals

The prototype is designed to:

provide a menu for selecting and navigating between operating modes;
play a selection of pre-programmed songs;
let users play musical notes in Free Play mode;
provide a Piano Tiles mode that checks note order and timing;
provide a multiple-choice Music Quiz using available quiz songs;
display menus, songs, instructions, and results on the TFT display;
give visual and audible feedback using LEDs and a buzzer;
connect to a cloud music service through Wi-Fi where applicable.
Planned modes

Mode	Description
Music Playback	Select, play, pause, resume, and skip available songs.
Free Play	Create notes using the available note controls.
Piano Tiles	Repeat an ordered musical sequence and receive correct/incorrect feedback.
Music Quiz	Listen to a song and answer a multiple-choice question.
Hardware

The current design is based on a LILYGO T-Display ESP32. The ESP32 manages inputs, screen output, sound, LEDs, and Wi-Fi communication.

Main components

LILYGO T-Display ESP32 with built-in 1.14-inch TFT screen
Built-in push buttons for initial menu navigation
Additional push buttons / note controls (pin allocation in progress)
Passive melody buzzer / sound output
External feedback LEDs
Optional infrared components for extra interaction
USB 5 V power supply
Azure cloud music service (planned)
The final wiring, GPIO allocation, cloud endpoint, and component list are still being refined during the next sprints.
Current architecture

text
Buttons / note controls ──GPIO──> ESP32 <──USB 5 V power
                                     │
                   ┌─────────────────┼─────────────────┐
                   │                 │                 │
              TFT display        Buzzer             LEDs
              (SPI / I²C)      (PWM / GPIO)       (GPIO)
                                     │
                                  Wi-Fi
                                     │
                         Cloud music service
Repository structure

The folder names below represent the intended structure and will be completed as development progresses.

text
.
├── docs/          # Design report, requirements, diagrams, and sprint evidence
├── firmware/      # ESP32 source code
├── hardware/      # Wiring diagrams, GPIO mapping, and component information
├── tests/         # Test plans and test results
└── README.md
Development status

Area	Status
System requirements	Initial version completed
Hardware architecture	Initial version completed
Component and GPIO selection	In progress
ESP32 firmware	Planned / in progress
User interface and menu	Planned
Music playback and games	Planned
Cloud music integration	Planned
Testing and final integration	Planned
Getting started

The project is currently in its early development stage. Setup instructions will be added once the firmware structure and final GPIO mapping have been confirmed.

Planned development environment:

ESP32-compatible board support
Arduino IDE or PlatformIO
USB data cable
Required display, Wi-Fi, and audio libraries (to be specified)
Team

Group 3

An Khang An Khang Tran
Patrick Oliveiros Quintino
Kieran Doherty
Adrian Grosclaude
Hasnait Ansari
Supervisor: Clair Moore
Product Owner: Wesley Van Der Velde
Programme: Applied Computer Science, The Hague University of Applied Sciences

Documentation

The technical design report is being expanded throughout the project. Future updates will include:

final hardware wiring and pin mapping;
firmware architecture and module descriptions;
cloud API details;
integration and test results;
user instructions and demonstration material.
License

This is a student project created for educational purposes at THUAS. A formal software license has not yet been selected.
