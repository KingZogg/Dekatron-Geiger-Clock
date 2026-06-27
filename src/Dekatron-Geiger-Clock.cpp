// =================================================================================
// SIMPLIFIED DEKATRON DISPLAY CONTROLLER - COMPILABLE VERSION
// =================================================================================
#include <Arduino.h>

// === HARDWARE CONFIGURATION ===
const int TOTAL_TUBES = 5;
const int TUBE_PINS[][3] = {
  {12, 13, 11},  // Tube 0 (Guide1, Guide2, Index)
  {9, 10, 8},    // Tube 1
  {6, 7, 5},     // Tube 2
  {3, 4, 2},     // Tube 3
  {30, 32, 28}   // Tube 4
};

// === EFFECT ENUMS ===
enum EffectType { 
    LINE_FILL,      // Simple line filling
    LINE_ROTATE,    // Rotating line
    PENDULUM,       // Bouncing motion
    RADAR_SCAN      // Circular sweep
};

// === CONFIGURATION STRUCTURE ===
struct TubeConfig {
    int active;           // ON/OFF state (1=on, 0=off)
    EffectType effect;    // Animation type
    int length;           // Line length (0-30)
    int direction;        // Direction (0=CW, 1=CCW)
    unsigned long refreshRate;  // Update rate in ms
};

// === PLAYLIST STEPS ===
const int TOTAL_STEPS = 4;
TubeConfig playlist[TOTAL_STEPS][TOTAL_TUBES] = {
    // Step 1: Basic line fill
    {{1, LINE_FILL, 15, 0, 200}, {1, LINE_FILL, 15, 0, 200}, 
     {1, LINE_FILL, 15, 0, 200}, {1, LINE_FILL, 15, 0, 200}, 
     {1, LINE_FILL, 15, 0, 200}},
    
    // Step 2: Rotating lines
    {{1, LINE_ROTATE, 10, 0, 200}, {1, LINE_ROTATE, 10, 1, 200},
     {1, LINE_ROTATE, 10, 0, 200}, {1, LINE_ROTATE, 10, 1, 200},
     {1, LINE_ROTATE, 10, 0, 200}},
    
    // Step 3: Pendulum effect
    {{1, PENDULUM, 5, 0, 200}, {1, PENDULUM, 5, 0, 200},
     {1, PENDULUM, 5, 0, 200}, {1, PENDULUM, 5, 0, 200},
     {1, PENDULUM, 5, 0, 200}},
    
    // Step 4: Radar scan
    {{1, RADAR_SCAN, 30, 0, 200}, {1, RADAR_SCAN, 30, 0, 200},
     {1, RADAR_SCAN, 30, 0, 200}, {1, RADAR_SCAN, 30, 0, 200},
     {1, RADAR_SCAN, 30, 0, 200}}
};

// === GLOBAL VARIABLES ===
int tubePositions[TOTAL_TUBES] = {0};
bool tubeActive[TOTAL_TUBES] = {true};
unsigned long lastUpdate[TOTAL_TUBES] = {0};
int currentStep = 0;
unsigned long stepStartTime = 0;

// === HARDWARE SETUP ===
void setup() {
    Serial.begin(115200);
    Serial.println("Dekatron Display Controller - Simplified Version");
    
    for (int i = 0; i < TOTAL_TUBES; i++) {
        pinMode(TUBE_PINS[i][0], OUTPUT);  // Guide1
        pinMode(TUBE_PINS[i][1], OUTPUT);  // Guide2  
        pinMode(TUBE_PINS[i][2], INPUT_PULLUP);  // Index
    }
    
    stepStartTime = millis();
    Serial.println("System initialized. Starting playlist...");
}

// === MAIN LOOP ===
void loop() {
    unsigned long now = millis();
    
    // Process current step
    for (int tube = 0; tube < TOTAL_TUBES; tube++) {
        if (playlist[currentStep][tube].active) {
            updateTube(tube, playlist[currentStep][tube]);
        }
    }
    
    // Advance to next step after delay
    if (now - stepStartTime > 5000) {  // 5 second per step
        currentStep = (currentStep + 1) % TOTAL_STEPS;
        stepStartTime = now;
        Serial.print("Advancing to step ");
        Serial.println(currentStep + 1);
    }
}

// === TUBE UPDATE FUNCTION ===
void updateTube(int tube, TubeConfig config) {
    unsigned long now = millis();
    
    // Only update if enough time has passed
    if (now - lastUpdate[tube] < config.refreshRate) return;
    lastUpdate[tube] = now;
    
    // Simple state machine for effects
    switch(config.effect) {
        case LINE_FILL:
            // Simple line animation - increment position
            tubePositions[tube] = (tubePositions[tube] + 1) % 30;
            break;
            
        case LINE_ROTATE:
            // Rotate line position
            tubePositions[tube] = (tubePositions[tube] + 1) % 30;
            break;
            
        case PENDULUM:
            // Simple bouncing motion with fixed length
            static int pendulumPos[TOTAL_TUBES] = {0};
            static bool pendulumDir[TOTAL_TUBES] = {true};
            if (pendulumDir[tube]) {
                pendulumPos[tube]++;
                if (pendulumPos[tube] >= config.length) pendulumDir[tube] = false;
            } else {
                pendulumPos[tube]--;
                if (pendulumPos[tube] <= 0) pendulumDir[tube] = true;
            }
            tubePositions[tube] = pendulumPos[tube];
            break;
            
        case RADAR_SCAN:
            // Sweep across full range
            tubePositions[tube] = (tubePositions[tube] + 1) % 30;
            break;
    }
    
    // Update hardware
    updateHardware(tube, tubePositions[tube]);
}

// === HARDWARE CONTROL ===
void updateHardware(int tube, int position) {
    // Simple positioning logic - simplified from original complex code
    
    // Clear both guide pins first
    digitalWrite(TUBE_PINS[tube][0], LOW);
    digitalWrite(TUBE_PINS[tube][1], LOW);
    
    // Set appropriate guide pin based on position
    // This is a simplified version - actual implementation would depend on your hardware
    if (position % 3 == 1) {
        digitalWrite(TUBE_PINS[tube][0], HIGH);
    } else if (position % 3 == 2) {
        digitalWrite(TUBE_PINS[tube][1], HIGH);
    }
    
    // Optional: Print position for debugging
    static unsigned long lastPrint = 0;
    if (millis() - lastPrint > 1000) {
        lastPrint = millis();
        Serial.print("Tube ");
        Serial.print(tube);
        Serial.print(": Position ");
        Serial.println(position);
    }
}

// === DEBUG FUNCTIONS ===
void printCurrentState() {
    Serial.print("Step ");
    Serial.print(currentStep + 1);
    Serial.print(" - Tube positions: ");
    for (int i = 0; i < TOTAL_TUBES; i++) {
        Serial.print(tubePositions[i]);
        Serial.print(" ");
    }
    Serial.println();
}