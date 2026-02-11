#include <Arduino.h>
#include <Servo.h>

const int hallPin = 2;    // Pino onde está conectado o sensor Hall
const int servoPinA = 9;  // Servo 1
const int servoPinB = 10; // Servo 2

const float perimetroRoda = 1.57; // metros por giro da roda

volatile unsigned long lastPulseTime = 0;
volatile unsigned long pulseInterval = 1000;

Servo servoA;
Servo servoB;

void setup()
{
  pinMode(hallPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(hallPin), contarPulso, FALLING);

  servoA.attach(servoPinA);
  servoB.attach(servoPinB);

  servoA.write(0);
  servoB.write(0);
}

void loop()
{
  noInterrupts();
  unsigned long intervalo = pulseInterval;
  interrupts();

  float velocidade = 0.0;

  if (intervalo > 0 && intervalo < 10000)
  {
    float freq = 1000.0 / intervalo;
    velocidade = freq * perimetroRoda * 3.6;
  }

  if (velocidade > 100.0)
  {
    velocidade = 100.0;
  }

  int angulo = map(velocidade, 0, 100, 0, 180);
  servoA.write(angulo);
  servoB.write(angulo);

  delay(100);
}

void contarPulso()
{
  unsigned long tempoAtual = millis();
  pulseInterval = tempoAtual - lastPulseTime;
  lastPulseTime = tempoAtual;
}