//-----------------------------------------------------
//Universidad del Valle de Guatemala
//BE3029- Electrónica Digital 2
//Victor Soto 23497
//sot23497@uvg.edu.gt
//23/09/2025
//Nombre:Laboratorio 6
//Mcu:ESP32 dev kit
//Entradas:Potenciometros y char en el monitor serial
//Salidas:LEDS,Pantalla LCD
//-----------------------------------------------------


//-----------------------------------------------------
//Librerias
#include <Arduino.h>
#include <stdint.h>
#include "driver/ledc.h"

#include <LiquidCrystal.h>
//-----------------------------------------------------


int cont=0;

void initBoton1(void);
volatile bool btn1pressed;
volatile uint32_t lastISRbtn1=0;



volatile bool btn2pressed;
volatile uint32_t lastISRbtn2 = 0;
void initBoton2(void);

#define Poten1 15
#define Poten2 4

#define en 13
#define rs 27
#define d4 33
#define d5 32
#define d6 22
#define d7 23

#define LED1 16
#define LED2 19
#define LED3 14



const int canalPWM = 0;  // Canal 0 de PWM(0-16)
const int canalPWM2 = 1;
const int canalPWM3 = 2;
const int frecuencia = 50; // 50 Hz (20 ms) 

const int resolucion = 8; // bits (0-255)

LiquidCrystal lcd(rs,en,d4,d5,d6,d7);


volatile float ADC1;
volatile float ADC2;


void setup() {
  Serial.begin(115200);
  pinMode(Poten1,INPUT);
  pinMode(Poten2,INPUT);
  pinMode(LED1,OUTPUT);
  pinMode(LED2,OUTPUT);
  pinMode(LED3,OUTPUT);
  lcd.begin(16, 2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Rojo:");
  lcd.setCursor(5,0);
  lcd.print("Verde:");
  lcd.setCursor(11,0);
  lcd.print("Azul:");

  ledcSetup(canalPWM,frecuencia,resolucion);//Canal,frecuencia,resolucion
  ledcAttachPin(LED1,canalPWM);//Pin y Canal

  ledcSetup(canalPWM2,frecuencia,resolucion);//Canal,frecuencia,resolucion
  ledcAttachPin(LED2,canalPWM2);//Pin y Canal

  ledcSetup(canalPWM3,frecuencia,resolucion);//Canal,frecuencia,resolucion
  ledcAttachPin(LED3,canalPWM3);
}

void loop() {
  if(Serial.available()){
  char c=Serial.read();

  if (c=='+'){
    cont++;
  }
  if (c=='-'){
    cont--;
  }
  if(cont>256){
    cont=0;
  }
  if(cont<0){
    cont=255;
  }
  ledcWrite(canalPWM3,cont);
  lcd.setCursor(12, 1); 
  lcd.print("    ");
  lcd.setCursor(12, 1); 
  lcd.print(cont);
  
  Serial.print("AZUL: ");
  Serial.println(cont);

  }
  ADC1=analogRead(Poten1);
	int reso=(ADC1/4095)*255;
	ledcWrite(canalPWM,reso);
  lcd.setCursor(0, 1); 
  lcd.print("    ");
  lcd.setCursor(0,1);
  lcd.print(reso,1);
  Serial.print("ROJO: ");
  Serial.println(reso);

  ADC2=analogRead(Poten2);
	int reso2=(ADC2/4095)*255;
	ledcWrite(canalPWM2,reso2);
  lcd.setCursor(6, 1); 
  lcd.print("    ");
  lcd.setCursor(6,1);
  lcd.print(reso2,1);
  
  Serial.print("VERDE: ");
  Serial.println(reso2);
  delay(100);
}
