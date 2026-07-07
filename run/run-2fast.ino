// ========================================================================
// Must be included to store the 812-row super large array in Flash memory
#include <avr/pgmspace.h> // Flash memory
// ========================================================================

// 1. Pin Setup
// ==========Motor 1============
int motorStepPin_1 = 5;     
int motorDirPin_1 = 6;      
int motorEnablePin_1 = 7;   
// ---------Motor 2--------------
int motorStepPin_2 = 2;     
int motorDirPin_2 = 3;      
int motorEnablePin_2 = 4;   
// ===============================
int MSPin_1 = 9;            
int MSPin_2 = 10;           
int MSPin_3 = 11;           
int encPhaseA_1 = 18;       
int encPhaseB_1 = 19;       
int encPhaseA_2 = 20;       
int encPhaseB_2 = 21;       
int blackButtonPin = A9;    
int greenButtonPin = A10;   
int potPin = A8;            
 
// 2. Variables
volatile int encCount_1 = 0;            
volatile int encCount_2 = 0;            
int currentStep_1 = 0;                  
int currentStep_2 = 0;                  
int desiredStep_1 = 0;                  
int desiredStep_2 = 0;                  
int currentPos = 0;                     
int lastPos = 438; // total lines of points                       
int stepdt = 30;     // speed control - 40 for 400-600,30 for 800                
int buttonPressed = 0;                  

// =========================================================================
//  581 lines of {motor1, motor2} to [812][2], PROGMEM automatically Flash
//  + positive is ACW - anti clockwise
// =========================================================================
const int trajectory[438][2] PROGMEM = {
{0,0},
{1,0},
{3,0},
{4,-1},
{6,-1},
{7,-1},
{9,-2},
{10,-2},
{12,-2},
{13,-2},
{15,-3},
{16,-3},
{17,-3},
{19,-4},
{20,-4},
{22,-4},
{23,-5},
{24,-5},
{26,-6},
{27,-6},
{28,-6},
{30,-7},
{31,-8},
{31,-9},
{30,-10},
{29,-10},
{28,-11},
{27,-11},
{26,-11},
{25,-12},
{24,-12},
{23,-13},
{23,-13},
{22,-14},
{22,-14},
{22,-15},
{22,-16},
{21,-17},
{21,-17},
{21,-18},
{21,-19},
{21,-20},
{21,-21},
{21,-21},
{21,-22},
{21,-23},
{21,-24},
{21,-25},
{21,-26},
{21,-27},
{22,-28},
{22,-28},
{22,-29},
{23,-30},
{23,-31},
{23,-32},
{24,-32},
{24,-34},
{25,-35},
{26,-36},
{26,-37},
{27,-38},
{28,-39},
{28,-39},
{29,-40},
{29,-41},
{30,-42},
{31,-43},
{31,-43},
{32,-44},
{33,-45},
{34,-46},
{34,-47},
{35,-48},
{36,-49},
{38,-50},
{39,-51},
{40,-52},
{41,-52},
{42,-53},
{42,-54},
{43,-55},
{44,-56},
{46,-57},
{47,-57},
{48,-58},
{48,-59},
{49,-59},
{50,-60},
{51,-61},
{52,-62},
{53,-63},
{53,-64},
{54,-65},
{54,-66},
{55,-67},
{56,-68},
{57,-69},
{58,-69},
{59,-70},
{60,-71},
{61,-71},
{62,-72},
{63,-72},
{64,-73},
{65,-73},
{66,-74},
{67,-74},
{68,-75},
{69,-76},
{70,-76},
{71,-77},
{72,-77},
{73,-78},
{74,-79},
{75,-79},
{76,-80},
{77,-81},
{78,-81},
{79,-82},
{80,-83},
{81,-83},
{82,-84},
{84,-85},
{85,-85},
{86,-86},
{87,-87},
{88,-87},
{89,-88},
{90,-89},
{91,-90},
{92,-90},
{93,-91},
{94,-92},
{95,-93},
{96,-94},
{97,-94},
{98,-95},
{99,-96},
{100,-97},
{101,-98},
{102,-98},
{103,-99},
{104,-100},
{105,-101},
{106,-102},
{107,-103},
{108,-104},
{109,-104},
{110,-105},
{111,-105},
{112,-106},
{113,-106},
{114,-106},
{115,-106},
{115,-106},
{115,-106},
{115,-105},
{115,-104},
{115,-103},
{115,-102},
{116,-102},
{116,-101},
{116,-100},
{116,-100},
{116,-99},
{116,-98},
{116,-97},
{116,-96},
{116,-95},
{116,-94},
{115,-93},
{115,-92},
{115,-91},
{115,-90},
{114,-89},
{114,-88},
{114,-87},
{114,-86},
{113,-85},
{113,-84},
{113,-83},
{113,-82},
{113,-81},
{113,-80},
{113,-79},
{112,-78},
{112,-77},
{112,-76},
{112,-75},
{112,-74},
{112,-74},
{112,-73},
{112,-72},
{112,-71},
{112,-70},
{112,-69},
{112,-68},
{112,-67},
{112,-67},
{112,-66},
{112,-65},
{113,-64},
{113,-63},
{113,-63},
{113,-62},
{113,-61},
{114,-61},
{114,-60},
{114,-59},
{115,-59},
{115,-58},
{116,-57},
{116,-57},
{116,-56},
{117,-56},
{117,-55},
{118,-55},
{118,-54},
{119,-54},
{119,-54},
{120,-53},
{121,-53},
{122,-52},
{122,-52},
{123,-51},
{124,-51},
{125,-51},
{126,-50},
{126,-50},
{127,-50},
{128,-50},
{129,-49},
{129,-49},
{130,-49},
{131,-49},
{132,-48},
{132,-48},
{133,-48},
{134,-48},
{135,-47},
{135,-47},
{136,-47},
{137,-47},
{138,-47},
{139,-47},
{140,-46},
{140,-46},
{141,-46},
{142,-46},
{143,-46},
{144,-46},
{145,-46},
{146,-45},
{147,-45},
{147,-45},
{148,-45},
{149,-45},
{150,-45},
{151,-45},
{152,-45},
{153,-45},
{154,-45},
{155,-45},
{156,-45},
{157,-45},
{157,-44},
{158,-44},
{159,-44},
{160,-44},
{161,-44},
{162,-44},
{163,-44},
{163,-43},
{163,-42},
{163,-41},
{163,-40},
{162,-40},
{161,-39},
{160,-38},
{160,-37},
{159,-36},
{158,-35},
{158,-34},
{157,-33},
{157,-32},
{156,-32},
{155,-31},
{155,-30},
{154,-29},
{153,-28},
{153,-27},
{152,-26},
{152,-25},
{151,-25},
{150,-24},
{150,-23},
{149,-22},
{149,-21},
{148,-20},
{147,-19},
{147,-19},
{146,-18},
{145,-17},
{145,-16},
{144,-15},
{144,-14},
{143,-13},
{143,-13},
{142,-12},
{141,-11},
{141,-10},
{140,-9},
{140,-8},
{139,-8},
{138,-7},
{138,-6},
{137,-5},
{137,-4},
{136,-4},
{136,-3},
{135,-2},
{134,-1},
{134,0},
{133,1},
{133,1},
{132,2},
{132,3},
{131,4},
{130,5},
{130,5},
{129,6},
{129,7},
{128,8},
{128,9},
{127,9},
{126,10},
{126,11},
{125,12},
{125,13},
{124,13},
{124,14},
{123,15},
{123,16},
{122,16},
{121,17},
{121,18},
{120,19},
{120,20},
{119,20},
{119,21},
{118,22},
{118,23},
{117,23},
{116,24},
{116,25},
{115,26},
{114,26},
{113,27},
{111,27},
{109,28},
{108,28},
{104,28},
{102,27},
{99,27},
{97,26},
{94,26},
{92,25},
{90,25},
{87,24},
{85,24},
{83,23},
{81,22},
{79,22},
{78,21},
{77,20},
{77,19},
{77,18},
{77,17},
{77,16},
{77,16},
{77,15},
{77,14},
{77,13},
{77,12},
{77,11},
{77,11},
{76,10},
{75,9},
{75,9},
{74,8},
{73,7},
{72,6},
{71,6},
{70,5},
{70,4},
{69,3},
{67,2},
{66,2},
{65,1},
{63,1},
{62,1},
{61,1},
{60,0},
{58,0},
{57,0},
{55,0},
{54,0},
{52,0},
{51,0},
{50,0},
{48,0},
{47,0},
{45,0},
{44,0},
{43,0},
{41,-1},
{41,-1},
{40,-2},
{40,-3},
{40,-3},
{40,-4},
{41,-5},
{42,-6},
{43,-6},
{43,-7},
{44,-8},
{45,-9},
{46,-9},
{47,-10},
{48,-11},
{48,-12},
{49,-13},
{50,-13},
{51,-14},
{53,-16},
{55,-18},
{57,-20}
};

// declare interrupt function
void encInc_1();
void encInc_2();

void setup() {
  pinMode(motorDirPin_1, OUTPUT);       
  pinMode(motorEnablePin_1, OUTPUT);    
  pinMode(motorStepPin_1, OUTPUT);      
  pinMode(motorDirPin_2 , OUTPUT);      
  pinMode(motorEnablePin_2, OUTPUT);    
  pinMode(motorStepPin_2, OUTPUT);      
  
  pinMode(MSPin_1, OUTPUT);             
  pinMode(MSPin_2, OUTPUT);             
  pinMode(MSPin_3, OUTPUT);             
  
  pinMode(encPhaseA_1, INPUT);         
  pinMode(encPhaseB_1, INPUT);         
  pinMode(encPhaseA_2, INPUT);         
  pinMode(encPhaseB_2, INPUT);         
  
  // Enable the internal pull-up resistor to prevent false triggering caused by floating button levels.
  pinMode(blackButtonPin, INPUT_PULLUP);      
  pinMode(greenButtonPin, INPUT_PULLUP);      
  pinMode(potPin, INPUT);              

  attachInterrupt(digitalPinToInterrupt(encPhaseA_1), encInc_1, CHANGE); 
  attachInterrupt(digitalPinToInterrupt(encPhaseB_1), encInc_1, CHANGE); 
  attachInterrupt(digitalPinToInterrupt(encPhaseA_2), encInc_2, CHANGE); 
  attachInterrupt(digitalPinToInterrupt(encPhaseB_2), encInc_2, CHANGE); 

  Serial.begin(115200); // Increase the baud rate to accommodate high-frequency data streams
  Serial.println("System Initialized. Waiting for input...");
}

void loop(){                              
  digitalWrite(motorEnablePin_1, HIGH);  // Cut off the power supply to allow manual resetting of the robotic arm to zero position.        
  digitalWrite(motorEnablePin_2, HIGH);          
  buttonPressed = 0;                         

  // Polling for button press
  while (buttonPressed == 0) {                 
    if (analogRead(blackButtonPin) < 100) {      
      buttonPressed = 1;                       
    }
    else if (analogRead(greenButtonPin) < 100) { 
      buttonPressed = 2;                       
    }
    delay(50);                               
  }
  
  encCount_1 = 0;                             
  encCount_2 = 0;                             
  
  digitalWrite(motorEnablePin_1, LOW);   // Lock the motor and prepare for operation 
  digitalWrite(motorEnablePin_2, LOW);          
   
  // Microstepping Setup 1/8 here
  digitalWrite(MSPin_1, LOW);                    
  digitalWrite(MSPin_2, HIGH);                    
  digitalWrite(MSPin_3, LOW);                    
   
  currentPos = 0;
  currentStep_1 = 0; 
  currentStep_2 = 0;
   
  Serial.println("Executing Trajectory...");

  // Synchronous Blocking State Machine
  while (currentPos < lastPos)  {     
    
    // use pgm_read_word to read target step from Flash memo
    desiredStep_1 = pgm_read_word(&(trajectory[currentPos][0]));   
    desiredStep_2 = pgm_read_word(&(trajectory[currentPos][1]));    
    
    // =========== Motor 1 (Base) Control ===========
    if (currentStep_1 < desiredStep_1) {             
      digitalWrite(motorDirPin_1, LOW);     // HIGH --> LOW       
      digitalWrite(motorStepPin_1, HIGH);           
      delayMicroseconds(500); 
      digitalWrite(motorStepPin_1, LOW); 
      currentStep_1++; 
    }
    else if (currentStep_1 > desiredStep_1) {
      digitalWrite(motorDirPin_1, HIGH);    // LOW --> HIGH        
      digitalWrite(motorStepPin_1, HIGH);           
      delayMicroseconds(500);
      digitalWrite(motorStepPin_1, LOW);  
      currentStep_1--; 
    }

    // =========== Motor 2 (Elbow) Control ===========
    if (currentStep_2 < desiredStep_2) {        
      digitalWrite(motorDirPin_2, LOW);     // HIGH --> LOW         
      digitalWrite(motorStepPin_2, HIGH);           
      delayMicroseconds(500);
      digitalWrite(motorStepPin_2, LOW); 
      currentStep_2++;  
    }
    else if (currentStep_2 > desiredStep_2) {
      digitalWrite(motorDirPin_2, HIGH);    // LOW --> HIGH        
      digitalWrite(motorStepPin_2, HIGH);           
      delayMicroseconds(500);
      digitalWrite(motorStepPin_2, LOW); 
      currentStep_2--;  
    }

    // Synchronization barrier 
    // Both motors must reach the current target before proceeding to the next point.
    if (currentStep_1 == desiredStep_1 && currentStep_2 == desiredStep_2) {  
      currentPos++;
    }
     
    delay(stepdt); // speed control
    
    // Reduce the frequency of debug logs to avoid slowdowns caused by blocking
    if (currentPos % 100 == 0) {
        Serial.print("Pos: "); Serial.print(currentPos);
        Serial.print(" | Enc1: "); Serial.print(encCount_1);
        Serial.print(" | Enc2: "); Serial.println(encCount_2);
    }
  }
  
  Serial.println("Run Complete.");
  delay(1000);
}

// ===============================================================================================
// Encoder interrupt function (for telemetry monitoring only, not involved in closed-loop control)
// ===============================================================================================
void encInc_1() {
   static bool prevPhaseA;
   static bool prevPhaseB;
   bool currentPhaseA = digitalRead(encPhaseA_1);                                       
   bool currentPhaseB = digitalRead(encPhaseB_1); 
   if (currentPhaseA != prevPhaseA) {                                              
     if (digitalRead(encPhaseA_1) == HIGH && digitalRead(encPhaseB_1) == HIGH) encCount_1 ++;
     else if (digitalRead(encPhaseA_1) == HIGH && digitalRead(encPhaseB_1) == LOW) encCount_1 --;
     else if (digitalRead(encPhaseA_1) == LOW && digitalRead(encPhaseB_1) == HIGH) encCount_1 --;
     else encCount_1 ++;
   }
   else if (currentPhaseB != prevPhaseB) {                                         
     if (digitalRead(encPhaseA_1) == HIGH && digitalRead(encPhaseB_1) == HIGH) encCount_1 --;
     else if (digitalRead(encPhaseA_1) == HIGH && digitalRead(encPhaseB_1) == LOW) encCount_1 ++;
     else if (digitalRead(encPhaseA_1) == LOW && digitalRead(encPhaseB_1) == HIGH) encCount_1 ++;
     else encCount_1 --;
   }
   prevPhaseA = currentPhaseA; 
   prevPhaseB = currentPhaseB;  
}

void encInc_2() {
   static bool prevPhaseA;
   static bool prevPhaseB;
   bool currentPhaseA = digitalRead(encPhaseA_2);                                       
   bool currentPhaseB = digitalRead(encPhaseB_2); 
   if (currentPhaseA != prevPhaseA) {                                              
     if (digitalRead(encPhaseA_2) == HIGH && digitalRead(encPhaseB_2) == HIGH) encCount_2 ++;
     else if (digitalRead(encPhaseA_2) == HIGH && digitalRead(encPhaseB_2) == LOW) encCount_2 --;
     else if (digitalRead(encPhaseA_2) == LOW && digitalRead(encPhaseB_2) == HIGH) encCount_2 --;
     else encCount_2 ++;
   }
   else if (currentPhaseB != prevPhaseB) {                                      
     if (digitalRead(encPhaseA_2) == HIGH && digitalRead(encPhaseB_2) == HIGH) encCount_2 --;
     else if (digitalRead(encPhaseA_2) == HIGH && digitalRead(encPhaseB_2) == LOW) encCount_2 ++;
     else if (digitalRead(encPhaseA_2) == LOW && digitalRead(encPhaseB_2) == HIGH) encCount_2 ++;
     else encCount_2 --;
   }
   prevPhaseA = currentPhaseA; 
   prevPhaseB = currentPhaseB;  
}