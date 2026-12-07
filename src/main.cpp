#include <Arduino.h>

class Controllerboard;
class SimplePinoutNode;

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
    //Really dirty pointer declarations.
    SimplePinoutNode* Can_RX1;
    SimplePinoutNode* Can_RX2;
    SimplePinoutNode* Dio1;
    SimplePinoutNode* Dio2;
    SimplePinoutNode* Dio3;
    SimplePinoutNode* Dio4;
    SimplePinoutNode* Dio5;
    SimplePinoutNode* ErrorIO;
    SimplePinoutNode* HornIO;
    SimplePinoutNode* BrakeIO;
    SimplePinoutNode* BrakeRelay;
    SimplePinoutNode* LeftSignalIO;
    SimplePinoutNode* RightSignalIO;
    SimplePinoutNode* BattRelay;
    SimplePinoutNode* Throttle1IO;
    SimplePinoutNode* Throttle2IO;
    SimplePinoutNode* USART_TX;
    SimplePinoutNode* USART_RX;
    SimplePinoutNode* CanTx0;
    SimplePinoutNode* CanRx0;

    SimplePinoutNode* pinoutArr[53];

    //Function Declarations-----------------------------

    //Define  a new pinout location and add it to the array.
    void newPinout(SimplePinoutNode* &inPtr, String inName, int inNo) {
      inPtr = new SimplePinoutNode(inName, inNo);
      pinoutArr[inNo - 1] = inPtr;
      Serial.printf("Declared Pin #%i: %s\n", inNo, inName);
    }
    //Define all the pinouts.
    void definePinouts() {
      newPinout(Can_RX1, "Can_RX1", 1);
      newPinout(Can_RX2, "Can_RX2", 2);
      newPinout(Dio1, "Dio1", 3);
      newPinout(Dio2, "Dio2", 4);
      newPinout(Dio3, "Dio3", 5);
      newPinout(Dio4, "Dio4", 6);
      newPinout(Dio5, "Dio5", 7);
      newPinout(ErrorIO, "ErrorIO", 8);
      newPinout(HornIO, "HornIO", 9);
      newPinout(BrakeIO, "BrakeIO", 10);
      newPinout(BrakeRelay, "BrakeRelay", 11);
      newPinout(LeftSignalIO, "LeftSignalIO", 12);
      newPinout(RightSignalIO, "RightSignalIO", 13);
      newPinout(BattRelay, "BattRelay", 20);
      newPinout(Throttle1IO, "Throttle1IO", 23);
      newPinout(Throttle2IO, "Throttle1IO", 24);
      newPinout(USART_TX, "USART_TX", 27);
      newPinout(USART_RX, "USART_RX", 28);
      newPinout(CanTx0, "CanTx0", 29);
      newPinout(CanRx0, "CanRx0", 30);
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

    void pingSerial(){
      Serial.println("Pinged Serial.");
    }
};


//Put Function Declarations here:
int myFunction(int x, int y) {
  return x + y;
}

//Put Variable Declarations here.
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
