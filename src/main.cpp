#include <Arduino.h>
#include <SoftServo.h>
#include <ArduinoSTL.h>
#include <Keypad.h>
#include <Wire.h>

using namespace std;

SoftServo BaseServo;
SoftServo LowServo;
SoftServo MiddServo;
SoftServo HighServo;
SoftServo ClawServo;


enum  ServoNum{Base = 1,Low=2, Middle=3, High, Claw};

ServoNum ActiveServo = Base;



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
vector <ServoParameters> TestVector{
  {ServoNum::Base,270},{ServoNum::Low,270},{ServoNum::Middle,270},{ServoNum::High,270},{ServoNum::Claw,170},{ServoNum::Base,10},{ServoNum::Low,0},{ServoNum::Middle,0},{ServoNum::High,0},{ServoNum::Claw,0}};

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
}

void KeypadUsing(vector<char>INP)
{
  try
  {
    
    int Ang=0;
    bool ServoFlag=false;
    
    for (int i = 0;i<INP.size();i++)
    {
      char Obj = INP[i];
      switch(Obj)
      {
        case 'S':
        ServoFlag = true;
        switch (INP[i++])
        {
        case '>':
          ActiveServo++;
          if(ActiveServo>5)
          {
            ActiveServo = 1;
          }
          break;
        case '<':
        {
          ActiveServo--;
          if (ActiveServo<1)
          {
            ActiveServo = 5;
          }
          break;
        }
        
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
          ActiveServo = int(i++);
          continue;
          break;

        default:
          continue;
        //here must be output like wrong expr
          break;
        }
        case '<':
          if(ServoFlag){
              
          ActiveServo--;
          if (ActiveServo<0)
          {
            ActiveServo = 5;
          }
          break;
        
          }
          else
          {

          }


        case 'P':
          switch (INP[i++])
          {
          case 1:
            FullRotation(TestVector);
            continue;
            break;
          
          default:
            break;
          }

        
      }

    }


  }
  catch()
  {
    
  }
  


}

void loop() {
  char Key=kpd.getKey();
  switch (Key)
  {
  case 'E':
    KeypadUsing(Istream);
    Istream.clear();
    break;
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
  
  default:
    Istream.push_back(Key);
    break;
  }


}


