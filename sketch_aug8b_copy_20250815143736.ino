int motr1 = A0;
int motr2 = A1;
int led1 = 2;
int motl1 = 3;
int motl2 = 4;
int ena = 5;
int enb = 6;
int bell = 7;
int ir1 = 8;
int ir2 = 9;
//int flam = 10;
int echo = 11;
int trig = 12;
int led2 = 13;
int led3 = A2;
long dur;
int dist;
char reading;
int speedMotor;
bool isAutoMode = false;
unsigned long Itime= 0;
const unsigned long Ftime = 300;

void setup() {
  Serial.begin(9600);
  pinMode(motl1, OUTPUT);
  pinMode(motl2, OUTPUT);
  pinMode(motr1, OUTPUT);
  pinMode(motr2, OUTPUT);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(bell, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(trig, OUTPUT);
  pinMode(ir1, INPUT);
  pinMode(ir2, INPUT);
  pinMode(ena, OUTPUT);
  pinMode(enb, OUTPUT);
 // pinMode(flam, OUTPUT);
  digitalWrite(trig, LOW);
}

void loop() {
  if (Serial.available() > 0) {
    reading = Serial.read();
    
    if ((reading == 'X' || reading == 'x') && 
        (millis() - Itime > Ftime)) {
      isAutoMode = (reading == 'X');
      Itime = millis();
      stop(); 
    }

    if (!isAutoMode) { 
       digitalWrite(trig, LOW);
       delayMicroseconds(2);
       digitalWrite(trig, HIGH);
       delayMicroseconds(10);
       digitalWrite(trig, LOW);
       dur = pulseIn(echo, HIGH);
       dist = dur * 0.034 / 2;

      speedMotor = 255; 
      if (reading == 'F') forward();
      else if (reading == 'B') backward();
      else if (reading == 'R') right();
      else if (reading == 'L') left();
      else if (reading == 'S') stop();
      else if (reading == 'V') {
       digitalWrite(bell,HIGH);
      }
      else{
       digitalWrite(bell,LOW);
      };
       if (dist > 0 && dist <= 15) { 
    digitalWrite(bell, HIGH);
    delay(100);
    digitalWrite(bell, LOW);
  }
    }
     /* int flameState = digitalRead(flam);
  if (flameState == 0) 
    {
    backward();
    delay(500);
    stop();
    return;
    }
    */
  }

  if (isAutoMode) {
    speedMotor = 80;
    followLine();
  }
  delay(20);
}

void followLine()
 {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  dur = pulseIn(echo, HIGH);
  dist = dur * 0.034 / 2;
  //Serial.println(dist);

  int rightIR = digitalRead(ir1);
  int leftIR = digitalRead(ir2);
  
  if (dist > 0 && dist <= 15) { 
    stop();
    digitalWrite(bell, HIGH);
    delay(100);
    digitalWrite(bell, LOW);
    return;
  }

  if (leftIR == 0 && rightIR == 0) forward();
  else if (leftIR == 1 && rightIR == 0) left();
  else if (leftIR == 0 && rightIR == 1) right();
  else stop();
}

void forward() {
  analogWrite(ena, speedMotor);
  analogWrite(enb, speedMotor);
  digitalWrite(motl1, LOW);
  digitalWrite(motl2, HIGH);
  digitalWrite(motr1, LOW);
  digitalWrite(motr2, HIGH);
  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);
  digitalWrite(led2, LOW);
}

void backward() {
  analogWrite(ena, speedMotor);
  analogWrite(enb, speedMotor);
  digitalWrite(motl1, HIGH);
  digitalWrite(motl2, LOW);
  digitalWrite(motr1, HIGH);
  digitalWrite(motr2, LOW);
  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);
  digitalWrite(led3, HIGH);
}

void left() {
  analogWrite(ena, speedMotor);
  analogWrite(enb, speedMotor);
  digitalWrite(motl1, LOW);
  digitalWrite(motl2, HIGH);
  digitalWrite(motr1, LOW);
  digitalWrite(motr2, LOW);
  digitalWrite(led1, HIGH);
  digitalWrite(led2, LOW);
  digitalWrite(led3, LOW);
}

void right() {
  analogWrite(ena, speedMotor);
  analogWrite(enb, speedMotor);
  digitalWrite(motl1, LOW);
  digitalWrite(motl2, LOW);
  digitalWrite(motr1, LOW);
  digitalWrite(motr2, HIGH);
  digitalWrite(led1, LOW);
  digitalWrite(led2, HIGH);
  digitalWrite(led3, LOW);
}

void stop() {
  analogWrite(ena, 0);
  analogWrite(enb, 0);
  digitalWrite(motl1, LOW);
  digitalWrite(motl2, LOW);
  digitalWrite(motr1, LOW);
  digitalWrite(motr2, LOW);
  digitalWrite(led1, HIGH);
  digitalWrite(led2, HIGH);
  digitalWrite(led3, LOW);
}
