#include <Arduino.h>

class ControllerBoard {
  private:
    //Really dirty pointer declarations.
    //If possible, it'd be nice to make this less ugly and more streamlined.
    SimplePinoutNode* Can_RX1       = newPinout("Can_RX1",       1);
    SimplePinoutNode* Can_RX2       = newPinout("Can_RX2",       2);
    SimplePinoutNode* Dio1          = newPinout("Dio1",          3);
    SimplePinoutNode* Dio2          = newPinout("Dio2",          4);
    SimplePinoutNode* Dio3          = newPinout("Dio3",          5);
    SimplePinoutNode* Dio4          = newPinout("Dio4",          6);
    SimplePinoutNode* Dio5          = newPinout("Dio5",          7);
    SimplePinoutNode* ErrorIO       = newPinout("ErrorIO",       8);
    SimplePinoutNode* HornIO        = newPinout("HornIO",        9);
    SimplePinoutNode* BrakeIO       = newPinout("BrakeIO",       10);
    SimplePinoutNode* BrakeRelay    = newPinout("BrakeRelay",    11);
    SimplePinoutNode* LeftSignalIO  = newPinout("LeftSignalIO",  12);
    SimplePinoutNode* RightSignalIO = newPinout("RightSignalIO", 13);
    SimplePinoutNode* BattRelay     = newPinout("BattRelay",     20);
    SimplePinoutNode* Throttle1IO   = newPinout("Throttle1IO",   23);
    SimplePinoutNode* Throttle2IO   = newPinout("Throttle1IO",   24);
    SimplePinoutNode* USART_TX      = newPinout("USART_TX",      27);
    SimplePinoutNode* USART_RX      = newPinout("USART_RX",      28);
    SimplePinoutNode* CanTx0        = newPinout("CanTx0",        29);
    SimplePinoutNode* CanRx0        = newPinout("CanRx0",        30);

    //Class Declarations
    SimplePinoutNode* newPinout(String inName, int inNo) {
      return new SimplePinoutNode(inName, inNo);
    }


  public:

    //Constructor
    ControllerBoard() {
      Serial.println("ControllerBoard Initialization");
    }

    //input a pins number and if the pulse is high (1) or not. Outputs to pin.
    void sendToPin(SimplePinoutNode* pinoutNode, bool pulseHigh) {
      digitalWrite(pinoutNode->pinNo, pulseHigh);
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