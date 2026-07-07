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
int lastPos = 581; // total lines of points                       
int stepdt = 39;     // speed control - 40 for 400-600,30 for 800                
int buttonPressed = 0;                  

// =========================================================================
//  581 lines of {motor1, motor2} to [812][2], PROGMEM automatically Flash
//  + positive is ACW - anti clockwise
// =========================================================================
const int trajectory[581][2] PROGMEM = {
{0,0},
{1,0},
{2,0},
{3,0},
{4,-1},
{5,-1},
{7,-1},
{8,-1},
{9,-1},
{10,-1},
{11,-2},
{12,-2},
{13,-2},
{14,-2},
{15,-2},
{16,-3},
{17,-3},
{18,-3},
{19,-3},
{20,-3},
{21,-4},
{22,-4},
{23,-4},
{24,-4},
{25,-5},
{26,-5},
{27,-5},
{28,-5},
{29,-6},
{30,-6},
{30,-7},
{31,-7},
{31,-8},
{30,-8},
{29,-9},
{29,-9},
{28,-9},
{27,-9},
{26,-10},
{25,-10},
{25,-10},
{24,-11},
{23,-11},
{23,-11},
{22,-12},
{22,-12},
{22,-13},
{22,-13},
{22,-14},
{21,-14},
{21,-15},
{21,-15},
{21,-16},
{21,-16},
{21,-17},
{21,-17},
{21,-18},
{21,-18},
{21,-19},
{21,-19},
{21,-20},
{21,-21},
{21,-21},
{21,-22},
{21,-22},
{22,-23},
{22,-24},
{22,-24},
{22,-25},
{23,-26},
{23,-26},
{23,-27},
{23,-27},
{24,-28},
{24,-28},
{24,-29},
{25,-30},
{25,-30},
{26,-31},
{26,-32},
{27,-32},
{27,-33},
{28,-33},
{28,-34},
{29,-34},
{29,-35},
{30,-35},
{30,-36},
{31,-36},
{31,-37},
{32,-37},
{32,-38},
{33,-39},
{34,-39},
{34,-40},
{35,-41},
{36,-41},
{36,-42},
{37,-42},
{38,-43},
{39,-44},
{39,-44},
{40,-44},
{41,-45},
{41,-45},
{42,-46},
{42,-46},
{43,-47},
{44,-47},
{44,-48},
{45,-48},
{46,-49},
{47,-49},
{48,-50},
{48,-50},
{49,-51},
{50,-51},
{51,-52},
{51,-52},
{52,-53},
{52,-53},
{53,-54},
{53,-55},
{54,-56},
{54,-56},
{54,-57},
{55,-58},
{56,-58},
{56,-58},
{57,-59},
{58,-59},
{59,-60},
{59,-60},
{60,-60},
{61,-61},
{61,-61},
{62,-61},
{63,-62},
{64,-62},
{64,-62},
{65,-63},
{66,-63},
{67,-63},
{68,-64},
{68,-64},
{69,-65},
{70,-65},
{71,-65},
{71,-66},
{72,-66},
{73,-67},
{74,-67},
{74,-67},
{75,-68},
{76,-68},
{77,-69},
{77,-69},
{78,-70},
{79,-70},
{80,-70},
{81,-71},
{81,-71},
{82,-72},
{83,-72},
{84,-73},
{84,-73},
{85,-74},
{86,-74},
{87,-74},
{87,-75},
{88,-75},
{89,-76},
{90,-76},
{91,-77},
{91,-77},
{92,-78},
{93,-78},
{94,-79},
{95,-79},
{95,-80},
{96,-80},
{97,-81},
{98,-81},
{98,-82},
{99,-83},
{100,-83},
{101,-84},
{102,-84},
{102,-85},
{103,-85},
{104,-86},
{105,-86},
{106,-87},
{107,-88},
{107,-88},
{108,-89},
{109,-89},
{110,-90},
{111,-90},
{111,-90},
{112,-91},
{113,-91},
{113,-91},
{114,-91},
{114,-91},
{115,-91},
{115,-91},
{115,-91},
{115,-90},
{115,-90},
{115,-89},
{115,-88},
{115,-88},
{115,-87},
{116,-87},
{116,-86},
{116,-86},
{116,-86},
{116,-85},
{116,-85},
{116,-84},
{116,-84},
{116,-83},
{116,-82},
{116,-82},
{116,-81},
{115,-80},
{115,-79},
{115,-79},
{115,-78},
{115,-77},
{114,-77},
{114,-76},
{114,-75},
{114,-75},
{114,-74},
{114,-73},
{114,-73},
{113,-72},
{113,-72},
{113,-71},
{113,-70},
{113,-70},
{113,-69},
{113,-68},
{113,-68},
{112,-67},
{112,-67},
{112,-66},
{112,-65},
{112,-65},
{112,-64},
{112,-64},
{112,-63},
{112,-63},
{112,-62},
{112,-61},
{112,-61},
{112,-60},
{112,-60},
{112,-59},
{112,-59},
{112,-58},
{112,-58},
{112,-57},
{112,-56},
{112,-56},
{112,-55},
{112,-55},
{113,-55},
{113,-54},
{113,-54},
{113,-53},
{113,-53},
{114,-52},
{114,-52},
{114,-51},
{114,-51},
{114,-51},
{115,-50},
{115,-50},
{115,-49},
{116,-49},
{116,-49},
{116,-48},
{117,-48},
{117,-48},
{117,-47},
{118,-47},
{118,-47},
{118,-47},
{119,-46},
{119,-46},
{120,-46},
{120,-45},
{121,-45},
{121,-45},
{122,-45},
{122,-44},
{123,-44},
{124,-44},
{124,-44},
{125,-43},
{125,-43},
{126,-43},
{126,-43},
{127,-43},
{128,-43},
{128,-42},
{129,-42},
{129,-42},
{130,-42},
{130,-42},
{131,-42},
{132,-41},
{132,-41},
{133,-41},
{133,-41},
{134,-41},
{134,-41},
{135,-41},
{136,-40},
{136,-40},
{137,-40},
{138,-40},
{138,-40},
{139,-40},
{139,-40},
{140,-40},
{141,-40},
{141,-39},
{142,-39},
{143,-39},
{143,-39},
{144,-39},
{145,-39},
{145,-39},
{146,-39},
{147,-39},
{147,-39},
{148,-39},
{149,-39},
{149,-39},
{150,-39},
{151,-38},
{151,-38},
{152,-38},
{153,-38},
{153,-38},
{154,-38},
{155,-38},
{155,-38},
{156,-38},
{157,-38},
{157,-38},
{158,-38},
{159,-38},
{160,-38},
{160,-38},
{161,-38},
{162,-38},
{162,-38},
{162,-37},
{163,-37},
{163,-37},
{163,-36},
{163,-36},
{163,-35},
{163,-35},
{162,-34},
{161,-33},
{160,-33},
{160,-32},
{160,-31},
{159,-31},
{159,-30},
{158,-30},
{158,-29},
{157,-29},
{157,-28},
{156,-27},
{156,-27},
{155,-26},
{155,-26},
{154,-25},
{154,-25},
{153,-24},
{153,-23},
{152,-23},
{152,-22},
{152,-22},
{151,-21},
{151,-21},
{150,-20},
{150,-20},
{149,-19},
{149,-18},
{148,-18},
{148,-17},
{147,-17},
{147,-16},
{147,-16},
{146,-15},
{146,-15},
{145,-14},
{145,-14},
{144,-13},
{144,-12},
{143,-12},
{143,-11},
{143,-11},
{142,-10},
{142,-10},
{141,-9},
{141,-9},
{140,-8},
{140,-8},
{139,-7},
{139,-7},
{139,-6},
{138,-5},
{138,-5},
{137,-4},
{137,-4},
{136,-3},
{136,-3},
{136,-2},
{135,-2},
{135,-1},
{134,-1},
{134,0},
{133,0},
{133,1},
{133,1},
{132,2},
{132,2},
{131,3},
{131,3},
{130,4},
{130,4},
{130,5},
{129,5},
{129,6},
{128,6},
{128,7},
{127,8},
{127,8},
{127,9},
{126,9},
{126,10},
{125,10},
{125,11},
{124,11},
{124,12},
{124,12},
{123,13},
{123,13},
{122,14},
{122,14},
{122,15},
{121,15},
{121,16},
{120,16},
{120,17},
{119,17},
{119,18},
{119,18},
{118,19},
{118,19},
{117,20},
{117,20},
{117,21},
{116,21},
{116,22},
{115,22},
{115,23},
{114,23},
{113,23},
{112,23},
{110,24},
{109,24},
{108,24},
{106,24},
{104,24},
{103,24},
{101,23},
{99,23},
{97,23},
{95,22},
{94,22},
{92,22},
{90,21},
{89,21},
{87,21},
{85,20},
{84,20},
{82,20},
{81,19},
{79,19},
{78,18},
{78,17},
{77,17},
{77,16},
{77,16},
{77,15},
{77,15},
{77,14},
{77,14},
{77,13},
{77,13},
{77,12},
{77,11},
{77,11},
{77,10},
{77,10},
{77,9},
{76,9},
{75,8},
{75,8},
{74,7},
{73,7},
{73,6},
{72,6},
{71,5},
{71,5},
{70,4},
{70,4},
{69,3},
{68,3},
{67,2},
{66,2},
{66,1},
{65,1},
{63,1},
{62,1},
{61,0},
{60,0},
{59,0},
{58,0},
{56,0},
{55,0},
{54,0},
{53,0},
{52,0},
{51,0},
{49,0},
{48,0},
{47,0},
{46,0},
{45,0},
{44,0},
{43,0},
{41,0},
{41,-1},
{40,-1},
{40,-2},
{40,-2},
{40,-3},
{40,-3},
{41,-4},
{41,-4},
{42,-5},
{43,-5},
{43,-6},
{44,-6},
{44,-7},
{45,-7},
{46,-8},
{46,-8},
{47,-9},
{47,-9},
{48,-10},
{48,-10},
{49,-11},
{50,-11},
{50,-12},
{51,-12},
{51,-13},
{53,-14},
{55,-16},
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