#define F_CPU 16000000UL  // If your clock is actually 16 MHz
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <stdint.h>
volatile uint8_t flag = 0;
void data_movement_setup()
{
  
  DDRD|=((1<<DDD0)|(1<<DDD1)|(1<<DDD2));//make as o/p
}
ISR(INT1_vect)
{
 flag=1;
}

void interupt_setup()
{
  // Configure PD3 as input (INT1)
  DDRD &= ~(1 << DDD3);
  // Enable internal pull-up resistor
  PORTD |= (1 << PORTD3);
  EICRA&=~(1<<ISC10);//enabling falling edge
  EICRA|=(1<<ISC11);
  EIMSK|=(1<<INT1);//enable external intrupt request
  sei();
}
void green_interrupt_on()
{
  if(flag==1)
  {
    PORTD|=(1<<PORTD0); //green
    _delay_ms(10000);
    PORTD&=~(1<<PORTD0);
  }
  flag=0;

}

void traffic_light()
{
  PORTD|=(1<<PORTD0); //green
  _delay_ms(10000);
  PORTD&=~(1<<PORTD0);
 

  PORTD|=(1<<PORTD1); //orange
  _delay_ms(3000);
  PORTD&=~(1<<PORTD1);
  if(flag==1)
  {
    green_interrupt_on();
    return;
  }

  PORTD|=(1<<PORTD2); //red
  _delay_ms(10000);
  PORTD&=~(1<<PORTD2);
  if(flag==1)
  {
    green_interrupt_on();
    return;
  }
}

int main()
{
  data_movement_setup();
  interupt_setup();
  
  while(1)
  {
    traffic_light();
  }
}