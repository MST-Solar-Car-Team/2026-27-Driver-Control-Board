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

//Used for pinouts where only bool are sent. Subclasses should be used for more complex pinouts.
class SimplePinoutNode {
  private:
    bool status;
    int pinNo;
    String name;
  public:

    //Constructor
    SimplePinoutNode(String inName, int inputPinNo) {
      name = inName;
      pinNo = inputPinNo;
      status = false;
      Serial.printf("{0} - Pin #{1}.     Status: {2}", name, pinNo, status);
    }
    
    //Poll the last obtained status. Does not Poll. If you want to poll, use Poll Status.
    bool getStatus() {
      return status;
    }

    //TODO#########################
    //Poll the status of the pinout. Returns the status
    bool pollStatus(){
      //status = 
      return getStatus();
    }

    //Manually set the status. Shouldn't be used at all in final code.
    void statusOverride(bool newStatus) {
      status = newStatus;
    }

    //Send a boolean over the pinout.
    void sendStatus() {
      digitalWrite(pinNo, status);
    }
};

//The main body of our system. We should only instantiate one of these.
class ControllerBoard {
  private:

    //An array containing pointers to each of our pinouts. Pinouts not defined point to nullptr.
    SimplePinoutNode* pin[55]{nullptr};
    //Function Declarations-----------------------------

    //Define a single new pinout location and add it to the array.
    void newPinout(int inNo, String inName) {
      pin[inNo] = new SimplePinoutNode(inName, inNo);
      Serial.printf("Declared Pin #%i: %s\n", inNo, inName);
    }

    //Define all the pinouts.
    //newPinout([enumerator name], "[enumerator name]")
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
    //Example Input: sendToPin(ErrorIO, true); sendToPin(8, false);
    void sendToPin(int pinNo, bool pulseHigh) {
      digitalWrite(pinNo, pulseHigh);
    }

    //Get a pins status. If polling=true it'll poll the pin, otherwise it'll use the last polled status.
    //Example Input: getFromPin(ErrorIO); getFromPin(8, true); getFromPin(ErrorIO, false);
    bool getFromPin(int pinNo, bool polling=false) {
      if (polling) return pin[pinNo]->pollStatus();
      return pin[pinNo]->getStatus();
    }

    //Just here for debug.
    void pingSerial(String message = ""){
      if (message == ""){
        Serial.printf("Ping Message: %s\n", message);
      }
      Serial.println("Ping.");
    }
};


//Put Function Declarations here--------------------
int myFunction(int x, int y) {
  return x + y;
}

//Put Variable Declarations here--------------------
ControllerBoard controller;

//Setup and Loop.-----------------------------------

// put your setup code here, to run once:
void setup() {
  Serial.begin(115200);
  delay(1000);
}

// put your main code here, to run repeatedly:
void loop() {
  Serial.println("loop");
}
