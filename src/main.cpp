#include <Arduino.h>

class ControllerBoard {
  private:
    SimplePinoutNode* brakePin;
    SimplePinoutNode* hornPin;

    //input a pins number and if the pulse is high (1) or not. Outputs to pin.
    void sendToPin(SimplePinoutNode* pinoutNode, bool pulseHigh) {
      digitalWrite(pinoutNode->pinNo, pulseHigh);
    }

  public:
    ControllerBoard() {
      Serial.println("ControllerBoard Initialization");
      brakePin = new SimplePinoutNode("Brake", 10);
    }
};

//Used for pinouts where only bool are sent.
class SimplePinoutNode {
  public:
    bool status;
    int pinNo;
    String name;


    SimplePinoutNode(String inName, int inputPinNo) {
      name = inName;
      pinNo = inputPinNo;
      status = false;
      Serial.printf("{0} - Pin #{1}.     Status: {2}", name, pinNo, status);
    }
    bool getStatus() {
      return status;
    }
    void setStatus(bool newStatus) {
      status = setStatus;
    }
    void sendStatus() {
      digitalWrite(pinNo, status);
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