#include <Arduino.h>

class Controllerboard;
class SimplePinoutNode;

//Define a name for each pinout location.
enum pinouts {
  Can_RX1 = 1,
  Can_RX2 = 2,
  Dio1 = 3,
  Dio2 = 4,
  Dio3 = 5,
  Dio4 = 6,
  Dio5 = 7,
  ErrorIO = 8,
  HornIO = 9,
  BrakeIO = 10,
  BrakeRelay = 11,
  LeftSignalIO = 12,
  RightSignalIO = 13,
  BattRelay = 20,
  Throttle1IO = 23,
  Throttle2IO = 24,
  USART_TX = 27,
  USART_RX = 28,
  CanTx0 = 29,
  CanRx0 = 30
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
      status = newStatus;
    }
    void sendStatus() {
      digitalWrite(pinNo, status);
    }
};

class ControllerBoard {
  private:
    SimplePinoutNode* pin[60]{};

    //Function Declarations-----------------------------

    //Define  a new pinout location and add it to the array.
    void newPinout(int inNo, String inName) {
      pin[inNo] = new SimplePinoutNode(inName, inNo);
      Serial.printf("Declared Pin #%i: %s\n", inNo, inName);
    }

    //Define all the pinouts.
    // newPinout([enumerator name], "[enumerator name]")
    void definePinouts() {
      newPinout(Can_RX1, "Can_RX1");
      newPinout(Can_RX2, "Can_RX2");
      newPinout(Dio1, "Dio1");
      newPinout(Dio2, "Dio2");
      newPinout(Dio3, "Dio3");
      newPinout(Dio4, "Dio4");
      newPinout(Dio5, "Dio5");
      newPinout(ErrorIO, "ErrorIO");
      newPinout(HornIO, "HornIO");
      newPinout(BrakeIO, "BrakeIO");
      newPinout(BrakeRelay, "BrakeRelay");
      newPinout(LeftSignalIO, "LeftSignalIO");
      newPinout(RightSignalIO, "RightSignalIO");
      newPinout(BattRelay, "BattRelay");
      newPinout(Throttle1IO, "Throttle1IO");
      newPinout(Throttle2IO, "Throttle1IO");
      newPinout(USART_TX, "USART_TX");
      newPinout(USART_RX, "USART_RX");
      newPinout(CanTx0, "CanTx0");
      newPinout(CanRx0, "CanRx0");
    }

  public:

    //Constructor
    ControllerBoard() {
      Serial.println("ControllerBoard Initialization");
      definePinouts();
    }

    //input a pins number and if the pulse is high (1) or not. Outputs to pin.
    void sendToPin(SimplePinoutNode* pinoutNode, bool pulseHigh) {
      digitalWrite(pinoutNode->pinNo, pulseHigh);
    }

    //Just here for debug.
    void pingSerial(){
      Serial.println("Pinged Serial.");
    }
};


//Put Function Declarations here--------------------
int myFunction(int x, int y) {
  return x + y;
}

//Put Variable Declarations here--------------------
ControllerBoard controller;

//Setup and Loop.
void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  delay(1000);
}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.println("loop");
}
