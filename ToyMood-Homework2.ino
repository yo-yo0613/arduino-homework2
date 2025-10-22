const int LEDPin[3] = {9, 10, 11}; // 9 = RedLEDPin
                                   // 10 = GreenLEDPin
                                   // 11 = BlueLEDPin
const int ButtonPin = 2;           // 2 = ButtonPin

int ToyMood = 0;
const int NeutralMood = 10;
const int MaxMood = 20;
const int MinMood = 0;

unsigned long PreviousMillis = 0;
int FadingDirection = 1;
const long IntervalTime = 1000;

int ButtonState = 0;
bool ButtonPressed = false;

unsigned long TouchedTimer = 0;    // The Timer used for record the last touch time
unsigned long ReducedTimer = 0;    // The Timer used for record the last reduced point time
const long UnTouchInterval = 5000; // The Interval for decrease the mood
const long ReducedInterval = 1000;
const float breathSpeed = 0.002;   // 呼吸速度，數值越大呼吸越快（建議 0.001～0.005）

void setup() {
  for (int i = 0; i < 3; i++) {
    pinMode(LEDPin[i], OUTPUT);
  }
  pinMode(ButtonPin, INPUT);

  // Intialize the mood state
  ToyMood = NeutralMood;
}

void loop() {
  
  ShowLEDState(ToyMood);

  ButtonState = digitalRead(ButtonPin);

  if (ButtonState == HIGH && !ButtonPressed) {
    ToyMood = ToyMood + 1;
    if (ToyMood > MaxMood) ToyMood = MaxMood;
    // Update the touched Timer
    TouchedTimer = millis();
    ButtonPressed = true;
  }
  if (ButtonState == LOW && ButtonPressed) {
    ButtonPressed = false;
  }

  unsigned long CurrentTimer = millis();
  if (CurrentTimer - TouchedTimer >= UnTouchInterval) {
    // Reduce the point
    if (CurrentTimer - ReducedTimer > ReducedInterval) {
      ToyMood--;
      if (ToyMood < MinMood) ToyMood = MinMood;
      ReducedTimer = CurrentTimer;
    }
    
  }
}

void ShowLEDState(int state) {
  float brightnessInterval = 255 / 10.0;
  if (state >= NeutralMood) {
    analogWrite(LEDPin[0], 255);
    analogWrite(LEDPin[1], brightnessInterval * (ToyMood - NeutralMood));
    analogWrite(LEDPin[2], 255 - brightnessInterval * (ToyMood - NeutralMood));
  }
  else {
    analogWrite(LEDPin[0], 255 - brightnessInterval * (NeutralMood - ToyMood));
    analogWrite(LEDPin[1], brightnessInterval * (NeutralMood - ToyMood));
    analogWrite(LEDPin[2], 255);
  }
}
