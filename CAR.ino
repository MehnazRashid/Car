#include <SoftwareSerial.h>
SoftwareSerial BT_Serial(2, 3);

#define enA 10
#define in1 9
#define in2 8
#define in3 7
#define in4 6
#define enB 5

int bt_ir_data;
int speedValue = 80;

#define ir1 A5
#define ir2 A1
#define ir3 A0
#define ir4 12
#define ir5 11

#define echo A2
#define trigger A3
#define servo A4

#define ir6 4
#define ir7 13
int Set = 30;

int distance_F, distance_L, distance_R;

void setup()
{
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(enB, OUTPUT);

  pinMode(ir1, INPUT);
  pinMode(ir2, INPUT);
  pinMode(ir3, INPUT);
  pinMode(ir4, INPUT);
  pinMode(ir5, INPUT);
  pinMode(ir6, INPUT);
  pinMode(ir7, INPUT);

  analogWrite(enA, speedValue);
  analogWrite(enB, speedValue);

  Serial.begin(9600);
  BT_Serial.begin(9600);

  pinMode(echo, INPUT);
  pinMode(trigger, OUTPUT);
  pinMode(servo, OUTPUT);
}

void loop()
{
  if (BT_Serial.available() > 0)
  {
    bt_ir_data = BT_Serial.read();
  }

  if (bt_ir_data == 9)
  {
    lineFollower();
  }
  else if (bt_ir_data == 10)
  {
    obstacleavoidance();
  }
  else if (bt_ir_data == 1)
  {
    forword();
  }
  else if (bt_ir_data == 2)
  {
    backword();
  }
  else if (bt_ir_data == 3)
  {
    turnLeft();
  }
  else if (bt_ir_data == 4)
  {
    turnRight();
  }
  else if (bt_ir_data == 8 || bt_ir_data == 5)
  {
    Stop();
  }
  else if (bt_ir_data == 11)
  {
    handFollowing();
  }

  delay(10);
}

void lineFollower()
{
  int s1 = digitalRead(ir1);
  int s2 = digitalRead(ir2);
  int s3 = digitalRead(ir3);
  int s4 = digitalRead(ir4);
  int s5 = digitalRead(ir5);

  if ((s1 == 0) && (s2 == 0) && (s3 == 1) && (s4 == 0) && (s5 == 0))
  {
    forword();
  }
  else if ((s1 == 0) && (s2 == 1) && (s3 == 0) && (s4 == 0) && (s5 == 0))
  {
    turnLeft();
  }
  else if ((s1 == 1) && (s2 == 0) && (s3 == 0) && (s4 == 0) && (s5 == 0))
  {
    turnLeft();
  }
  else if ((s1 == 0) && (s2 == 0) && (s3 == 0) && (s4 == 1) && (s5 == 0))
  {
    turnRight();
  }
  else if ((s1 == 0) && (s2 == 0) && (s3 == 0) && (s4 == 0) && (s5 == 1))
  {
    turnRight();
  }
  else if ((s1 == 0) && (s2 == 0) && (s3 == 0) && (s4 == 1) && (s5 == 1))
  {
    turnRight();
  }
  else if ((s1 == 0) && (s2 == 0) && (s3 == 1) && (s4 == 1) && (s5 == 0))
  {
    turnRight();
  }
  else if ((s1 == 0) && (s2 == 1) && (s3 == 1) && (s4 == 0) && (s5 == 0))
  {
    turnLeft();
  }
  else if ((s1 == 1) && (s2 == 1) && (s3 == 0) && (s4 == 0) && (s5 == 0))
  {
    turnLeft();
  }
  else if ((s1 == 1) && (s2 == 0) && (s3 == 1) && (s4 == 0) && (s5 == 0))
  {
    turnLeft();
  }
  else if ((s1 == 0) && (s2 == 0) && (s3 == 1) && (s4 == 1) && (s5 == 1))
  {
    turnRight();
  }
  else if ((s1 == 1) && (s2 == 1) && (s3 == 1) && (s4 == 1) && (s5 == 1))
  {
    Stop();
  }
}

void handFollowing()
{
  distance_F = Ultrasonic_read();

  if (distance_F > 5 && distance_F < 20)
  {
    forword();
  }
  else
  {
    Stop();
    int ir6_value = digitalRead(ir7);
    int ir7_value = digitalRead(ir6);

    if (ir6_value == 0)
    {
      turnRight();
    }
    else if (ir7_value == 0)
    {
      turnLeft();
    }
  }
}

void obstacleavoidance()
{
  distance_F = Ultrasonic_read();
  if (distance_F > Set)
  {
    forword();
  }
  else
  {
    Check_side();
  }
  delay(10);
}

void servoPulse(int pin, int angle)
{
  int pwm = (angle * 11) + 500;
  digitalWrite(pin, HIGH);
  delayMicroseconds(pwm);
  digitalWrite(pin, LOW);
  delay(50);
}

long Ultrasonic_read()
{
  digitalWrite(trigger, LOW);
  delayMicroseconds(2);
  digitalWrite(trigger, HIGH);
  delayMicroseconds(10);
  long time = pulseIn(echo, HIGH);
  return time / 29 / 2;
}

void compareDistance()
{
  if (distance_L > distance_R)
  {
    turnLeft();
    delay(500);
    forword();
    delay(600);
    turnRight();
    delay(500);
    forword();
    delay(600);
    turnRight();
    delay(400);
  }
  else
  {
    turnRight();
    delay(500);
    forword();
    delay(600);
    turnLeft();
    delay(500);
    forword();
    delay(600);
    turnLeft();
    delay(400);
  }
}

void Check_side()
{
  Stop();
  delay(100);
  for (int angle = 70; angle <= 140; angle += 5)
  {
    servoPulse(servo, angle);
  }
  delay(300);
  distance_R = Ultrasonic_read();

  delay(100);
  for (int angle = 140; angle >= 0; angle -= 5)
  {
    servoPulse(servo, angle);
  }
  delay(500);
  distance_L = Ultrasonic_read();

  delay(100);
  for (int angle = 0; angle <= 70; angle += 5)
  {
    servoPulse(servo, angle);
  }
  delay(300);
  compareDistance();
}

void forword()
{
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  analogWrite(enA, speedValue);
  analogWrite(enB, speedValue);
}

void backword()
{
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  analogWrite(enA, speedValue);
  analogWrite(enB, speedValue);
}

void turnRight()
{
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  analogWrite(enA, speedValue);
  analogWrite(enB, speedValue);
}

void turnLeft()
{
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  analogWrite(enA, speedValue);
  analogWrite(enB, speedValue);
}

void Stop()
{
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}


