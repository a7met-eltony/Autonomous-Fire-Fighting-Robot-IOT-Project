#define enA 10
#define in1 9 
#define in2 8 
#define in3 7 
#define in4 6 
#define enB 5 
#define ir_R A0
#define ir_F A1
#define ir_L A2
#define servo A4
#define pump A5

int Speed = 255; 
int s1, s2, s3;

void setup(){ 
  Serial.begin(9600);
  pinMode(ir_R, INPUT); pinMode(ir_F, INPUT); pinMode(ir_L, INPUT);
  pinMode(enA, OUTPUT); pinMode(in1, OUTPUT); pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT); pinMode(in4, OUTPUT); pinMode(enB, OUTPUT);
  pinMode(servo, OUTPUT); pinMode(pump, OUTPUT);

  servoPulse(servo, 90); 
  delay(200);
  analogWrite(enA, Speed);
  analogWrite(enB, Speed);
}

void loop(){
  s1 = analogRead(ir_R);
  s2 = analogRead(ir_F);
  s3 = analogRead(ir_L);

  if(s2 > 800){ 
    Stop(); 
    digitalWrite(pump, LOW); 
    for(int angle = 45; angle <= 135; angle += 15){ servoPulse(servo, angle); }
    for(int angle = 135; angle >= 45; angle -= 15){ servoPulse(servo, angle); }
    servoPulse(servo, 90);
  }
  
  else if(s2 > 150){ 
    digitalWrite(pump, HIGH);
    forword();
  }

  else if(s1 > 150){ 
    digitalWrite(pump, HIGH);
    turnRight();
    delay(50); 
  }

  else if(s3 > 150){ 
    digitalWrite(pump, HIGH);
    turnLeft();
    delay(50);
  }
  
  else {
    digitalWrite(pump, HIGH);
    Stop();
  }
}

void servoPulse (int pin, int angle){
  int pwm = (angle * 11) + 500; 
  digitalWrite(pin, HIGH);
  delayMicroseconds(pwm);
  digitalWrite(pin, LOW);
  delay(100); 
}


void forword(){
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW); 
  digitalWrite(in4, HIGH); digitalWrite(in3, LOW); 
}

void turnRight(){ 
  digitalWrite(in1, LOW);  digitalWrite(in2, HIGH); 
  digitalWrite(in4, HIGH); digitalWrite(in3, LOW); 
}

void turnLeft(){
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW); 
  digitalWrite(in4, LOW);  digitalWrite(in3, HIGH); 
}

void Stop(){
  digitalWrite(in1, LOW); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); digitalWrite(in4, LOW);
}