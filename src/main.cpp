#include <Arduino.h>

class ControllerBoard {
  private:
    //Define Pinouts
    enum pinoutNo {
      pinErrorIO = 9,
      PinBrake = 10,
      PinHorn = 11
    };

    bool braking = false;
    bool hornActive = false;
    bool blinkLeftActive = false;
    bool blinkRightActive = false;

    float currentSpeed = 0.00;
    float wheelAngle;

    void sendToPin(int pinNo, bool sendVal) {
      Serial.println(pinNo, sendVal);
      digitalWrite(pinNo, sendVal);
    }

  public:
    ControllerBoard() {
      Serial.println("ControllerBoard Initialization");
    }
    int getWheelAngle() {
      return wheelAngle;
    }
    void examplePrint() {
      sendToPin(PinHorn, true);
      sendToPin(PinBrake, true);
    }
};
// put function declarations here:
int myFunction(int, int);
ControllerBoard controller;

void setup() {
  // put your setup code here, to run once:
  int result = myFunction(2, 3);
  controller.examplePrint();
  printf("Setup");
}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.println("loop");
}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}