#include <Arduino.h>
#include <SoftServo.h>
#include <ArduinoSTL.h>
#include <Keypad.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

using namespace std;

SoftServo BaseServo;
SoftServo LowServo;
SoftServo MiddServo;
SoftServo HighServo;
SoftServo ClawServo;

#define SCREEN_WIDTH 128 // for display
#define SCREEN_HEIGHT 64


enum  ServoNum{Base = 1,Low=2, Middle=3, High, Claw}; //enum of servos


ServoNum ActiveServo = Base;
bool DiffInChoice = false; //bool for < and >(switching actser or angel)
bool ProtocolChoising = false;
int CurrentNumb;
int PreviousNumber;

class ServoParameters
{  
public:
  
  ServoNum Number;
  int Angel;

  ServoParameters(ServoNum N, int a)
  {
    Number = N;
    Angel = a;
  }
  ServoParameters()
  {
    Number = Base;
    Angel  = 10;
  }
private:


};



void FullRotation(vector <ServoParameters> InVec)
{
  for (int i=0; i<InVec.size();i++)
  {
    switch (InVec[i].Number)
    {
    case Base:
      BaseServo.write(InVec[i].Number);
      break;

    case Low:
      LowServo.write(InVec[i].Number);
      break;

    case Middle:
      MiddServo.write(InVec[i].Number);
      break;

    case High:
      HighServo.write(InVec[i].Number);
      break;

    case Claw:
      ClawServo.write(InVec[i].Number);
      break;

    default:
      break;
    }
  }

}

void ActSerChange(char S)//some really stupid code
{
  switch (S)
  {
  case '>':
    if (ActiveServo == Claw)
    {
      ActiveServo = Base;
    }
    else 
    {
      ActiveServo >> 1;
    }
    break;
  case '<':
    if (ActiveServo == Base)
    {
      ActiveServo = Claw;
    }
    else 
    {
      ActiveServo << 1;
    }
    break;
  default:
    break;


  
}
}

void AngChange(char k) //another stupid func to write servos
{
  switch (k)
  {
  case '<':
    switch (ActiveServo)
    {
    case Base:
      BaseServo.write(BaseServo.read()-20);
      break;

    case Low:
      LowServo.write(LowServo.read()-20);
      break;

    case Middle:
      MiddServo.write(MiddServo.read()-20);
      break;

    case High:
      HighServo.write(HighServo.read()-20);
      break;

    case Claw:
      ClawServo.write(ClawServo.read()-20);
      break;
    }
    break;
  case '>':
    switch (ActiveServo)
    {
    case Base:
      BaseServo.write(BaseServo.read()+20);
      break;

    case Low:
      LowServo.write(LowServo.read()+20);
      break;

    case Middle:
      MiddServo.write(MiddServo.read()+20);
      break;

    case High:
      HighServo.write(HighServo.read()+20);
      break;

    case Claw:
      ClawServo.write(ClawServo.read()+20);
      break;
    }
    break;
  default:
    break;
  }
}

const byte ROWS = 4; 
const byte COLS = 4;

char keys[ROWS][COLS] = {
    {'1','2','3','C'}, //Claw(free or not)
    {'4','5','6','S'}, // Servo choice
    {'7','8','9','P'}, // P= protocol(which vector is used)
    {'<','0','>','E'}  //E = enter ojis
};

byte RowPins[ROWS] ={14,15,16,17};
byte ColPins[COLS] ={2,3,7,8};
vector <vector <ServoParameters>> Protocols
{
  {
  {ServoNum::Base,180},{ServoNum::Low,180},{ServoNum::Middle,180},{ServoNum::High,180},{ServoNum::Claw,180},{ServoNum::Base,0},{ServoNum::Low,0},{ServoNum::Middle,0},{ServoNum::High,0},{ServoNum::Claw,0}},

  
};

vector <char> PreviousChars {};




vector <ServoParameters> TestVector{
  {ServoNum::Base,180},{ServoNum::Low,180},{ServoNum::Middle,180},{ServoNum::High,180},{ServoNum::Claw,180},{ServoNum::Base,0},{ServoNum::Low,0},{ServoNum::Middle,0},{ServoNum::High,0},{ServoNum::Claw,0}};
vector <ServoParameters> PutOnTable{
  
};


Keypad kpd = Keypad( makeKeymap(keys), RowPins, ColPins, ROWS, COLS );

vector <char> Istream{}; //input from keypad

bool ClawCon = false;

void setup() {

  BaseServo.attach(5);
  LowServo.attach(11);
  MiddServo.attach(10);
  HighServo.attach(9);
  ClawServo.attach(6);

  pinMode(14,INPUT);
  pinMode(15,INPUT);
  pinMode(16,INPUT);
  pinMode(17,INPUT);

  int AngCl = ClawServo.read();
  if (AngCl < 85)
  {
    ClawCon = true;
  }
}


void loop() {
  char Key=kpd.getKey();
  Istream.push_back(Key);
  switch (Key)
  {
  
  case 'C':
    if(ClawCon){
      ClawServo.write(20);
      ClawCon = false;
    }
    else{
      ClawCon = true;
      ClawServo.write(150);
    }
    break;
  case 'E':
    PreviousNumber = 0;  // all this code is used to 'clear' settings (reset settings choice button)
    CurrentNumb = 0;
    DiffInChoice = false;
    ProtocolChoising = false;
    break;

  case 'S':
    DiffInChoice = true;
    break;
  case '>':
  case '<':
    if (DiffInChoice)
    {
      ActSerChange(Key);
    }
    
    else
    {
      AngChange(Key);
    }
    break;
  case 'P':
    ProtocolChoising = true;
    break;

  case '1':
  case '2':
  case '3':
  case '4':
  case '5':
  case '6': 
  case '7':
  case '8':
  case '9':
  case '0':
    int numm = Key - '0';
    if (PreviousNumber > 0)
    {
      PreviousNumber = PreviousNumber * 10 + numm;
    }
    else{
      
    }
  }


}


