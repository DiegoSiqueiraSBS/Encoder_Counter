#define F_CPU 16000000UL 
#include <avr/io.h> 
#include <avr/interrupt.h> 
#define TOP 57723           // TOP para 0,5s - 2Hz

int counter = 0;

ISR(TIMER1_OVF_vect) 
{ 
  PORTB ^= (1 << PB7);
  
  Serial.println(counter);
  counter = 0x00;

  TCNT1 = TOP;
} 

ISR(INT5_vect) {
  counter ++;
}

int main(void) {

  cli();

  Serial.begin(115200);

  DDRB |= (1 << PB7); 
  PORTB &= ~(1 << PB7);
  
  TCCR1B = (1<<CS12) | (0<<CS11)| (1<<CS10);//TC0 com prescaler de 1024
  TIMSK1 = 1<<TOIE1; 
  TCNT1 = TOP; 

//---------------------------------------------------------------------------

  DDRB |= (1 << PB7);
  PORTB &= ~(1 << PB7);
  
  DDRE &= ~(1 << PE5);
  PORTE |= (1 << PE5);  // INT5 - pino digital 3

  EIMSK |= (1 << INT5);

  EICRB &= ~(1 << ISC51);
  EICRB |= (1 << ISC50);

  sei();

  while(1) {
    
  }
}