#include <avr/io.h>
#include <avr/interrupt.h>
#define F_CPU 16000000
#include <util/delay.h>

volatile unsigned char pocitadlo = 0;
unsigned char cisla[]={0xc0,0xf9,0xA4,0xb0,0x99,0x92,0x82,0xd8,0x80,0x90,0x88,0x83,0xc6,0xA1,0x86,0x8e}; //prevod bin.cislo na 7segm. kod

int main(void)
{
	DDRK = 0x00; //PORTK cely jako vstup
	DDRB = 0xff; //PORTB cely jako vystup (7segment)
	DDRD = 0xff; //aktivace jedne pozice 7segmentu
	PORTD = 0b11011111; //vyberu si jednu pozici ze 7segmentu (a tu aktivuji)
	
	PCICR |= (1 << PCIE2); //zapnu preruseni pri zmene pinu
	PCMSK2 |= (1 << PCINT23) | (1 << PCINT22);//povolim preruseni od dvou vstupu
	sei();

    while (1) 
    {
		PORTB=cisla[pocitadlo];
		//_delay_ms(100);
    }
}

ISR(PCINT2_vect)
{
	if (!(PINK & (1 << PINK7)))
    {
        if(pocitadlo<9)
		{
		  pocitadlo++;	
		}
	
	_delay_ms(100);	
    }

	if (!(PINK & (1 << PINK6)))
    {
        if(pocitadlo>0)
		{
		  pocitadlo--;
		}
    
	_delay_ms(100);
	}
}
