#include <Servo.h>

Servo servo1;
Servo servo2;

const int led1Pin = 2;
const int led2Pin = 3;

int posAtual1 = 90;
int posAtual2 = 90;

void setup() {
  Serial.begin(9600);
  
  servo1.attach(9);
  servo2.attach(10);
  
  pinMode(led1Pin, OUTPUT);
  pinMode(led2Pin, OUTPUT);
  
  servo1.write(posAtual1);
  servo2.write(posAtual2);
}

void loop() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    
    // Comando para o Servo 1
    if (input.startsWith("S1:")) {
      int novoAngulo = input.substring(3).toInt();
      if (novoAngulo != posAtual1) {
        digitalWrite(led1Pin, HIGH); // Acende o LED do Servo 1
        servo1.write(novoAngulo);
        delay(300);                  // Tempo para o movimento
        digitalWrite(led1Pin, LOW);  // Apaga o LED
        posAtual1 = novoAngulo;
      }
    } 
    // Comando para o Servo 2
    else if (input.startsWith("S2:")) {
      int novoAngulo = input.substring(3).toInt();
      if (novoAngulo != posAtual2) {
        digitalWrite(led2Pin, HIGH); // Acende o LED do Servo 2
        servo2.write(novoAngulo);
        delay(300);                  // Tempo para o movimento
        digitalWrite(led2Pin, LOW);  // Apaga o LED
        posAtual2 = novoAngulo;
      }
    }
  }
}