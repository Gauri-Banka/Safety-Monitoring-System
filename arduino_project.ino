#include<LiquidCrystal.h>
#include<DHT.h>
#include<Servo.h>
#define MQ2 6
#define Type DHT22
int MQ2val;
int bt1,bt2;
int spos = 48,rpos = 0;
int rs = 7,en = 2,d4 = 8,d5 = 9,d6 = 10,d7 = 11;
int tPin = 12;
int s1 = 5;
int Bled = 3,buzzpin = 13;
int flag = 0;
float temC,temF,humu;
unsigned long pmillis = 0 ;
unsigned long lcdmillis = 0 ;
unsigned long servomillis = 0 ;
unsigned long q2millis = 0;
unsigned long buzz1millis = 0,buzz2millis = 0;
unsigned long blmillis = 0;
bool sactive = false;
bool sextend = false;
bool gasfault = false;
bool dhtfault = false;
bool gasState = false;
bool dhtState = false;
unsigned long onTime = 10000;
unsigned long offTime = 3000;
int dhtInterval = 1000;
int lcdInterval = 1000;
int q2interval = 1000;
int blInterval = 500;
int b1Interval = 1, b2Interval = 2;
int stime = 500;
DHT HT(tPin,Type);
Servo Myservo;
LiquidCrystal lcd(rs,en,d4,d5,d6,d7);
void setup() 
{
  pinMode(Bled,OUTPUT);
  pinMode(MQ2, INPUT);
  pinMode(buzzpin, OUTPUT);
  Myservo.attach(s1);
  lcd.begin(16,2);
  HT.begin();
  Serial.begin(9600);
}
void loop() 
{
  unsigned long cmillis = millis();
  if (cmillis - pmillis >= dhtInterval) 
  {
    pmillis = cmillis;
    humu = HT.readHumidity();
    temC = HT.readTemperature();
    temF = HT.readTemperature(true);
  }
  if (cmillis - q2millis >= q2interval) 
  {
    q2millis = cmillis;
    MQ2val = digitalRead(MQ2);
  }
  if (cmillis - lcdmillis >= lcdInterval) 
  {
    lcdmillis = cmillis;
    lcd.clear();
    if (flag == 0)
    {
        lcd.setCursor(0, 0);
        lcd.print("Temperature:");
        lcd.setCursor(0, 1);
        lcd.print(temC);
        lcd.print("C / ");
        lcd.print(temF);
        lcd.print("F");
    }
    else if(flag == 1)
    {
        lcd.setCursor(0, 0);
        lcd.print("Humidity:");
        lcd.setCursor(0, 1);
        lcd.print(humu);
        lcd.print("%");
    }
    else if(flag == 2)
    {
        lcd.setCursor(0, 0);
        lcd.print("Smoke:");
        lcd.setCursor(0, 1);
        if (!MQ2val)
        {
            lcd.print("Detected!");
        }
        else
        {
            lcd.print("Not Detected");
        }
    }
    flag++;
    if(flag>2)
    {
      flag = 0;
    }
  }
  if(temC >= 30.00)
  { 
    if(!sactive)
    {
      Myservo.write(spos);
      sactive = true;
      sextend = true;
      servomillis = cmillis;
    }
    else if(sextend && cmillis - servomillis >= onTime)
    {
      Myservo.write(rpos);
      sextend = false;
      servomillis = cmillis;
    }
    else if(!sextend && cmillis - servomillis >= offTime)
    {
      sactive = false;
    } 
  }
  if (isnan(temC)|| isnan(humu))
  {
    dhtfault = true;
  }
  if(dhtfault==true)
  {
    if (cmillis - blmillis >= blInterval)
      {
          blmillis = cmillis;

          dhtState = !dhtState;
          digitalWrite(Bled, dhtState);
      }
  }
  else
  {
      digitalWrite(Bled, LOW);
      dhtState = false;
  }
  if(dhtfault==true)
  {
    if(cmillis-buzz1millis >= b1Interval )
    {
      buzz1millis = cmillis;
      digitalWrite(buzzpin, HIGH);
    }
    if(cmillis-buzz2millis >= b2Interval )
    {
      buzz1millis = cmillis;
      digitalWrite(buzzpin, LOW);
    }
  }
}



