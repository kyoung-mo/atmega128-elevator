/*
 * project.c
 *
 * Created: 2021-06-04 오전 11:20:34
 * Author : project team
 */ 

#include <avr/io.h>
#define F_CPU 16000000UL
#include <util/delay.h>
#include <avr/interrupt.h>
#include <avr/common.h>

	void lcd_inst(unsigned char value)
	{
		PORTA &= ~0x02;
		_delay_ms(1);
		PORTA &= ~0x04;
		_delay_ms(1);
		PORTA |= 0x08;
		_delay_ms(1);
		PORTC = value;
		_delay_ms(1);
		PORTA &= 0x00;
		_delay_ms(1);
	}
	void lcd_data(unsigned char ch)
	{
		PORTA |= 0x02;
		_delay_ms(1);
		PORTA &= ~0x04;
		_delay_ms(1);
		PORTA |= 0x08;
		_delay_ms(1);
		PORTC = ch;
		_delay_ms(1);
		PORTA &= 0x00;
		_delay_ms(1);
	}
	void lcd_init()
	{
		_delay_ms(50);
		lcd_inst(0x38);
		_delay_ms(1);
		lcd_inst(0x0c);
		_delay_ms(1);
		lcd_inst(0x01);
		_delay_ms(1);
		lcd_inst(0x06);
		_delay_ms(1);

	}
	void lcd_out(unsigned char add, unsigned char cc)
	{
		lcd_inst(add | 0x80);
		_delay_ms(1);
		lcd_data(cc);
	}	
	void lcd_string(char line, char* text)
	{
		lcd_inst(line | 0x80);
		while (*text)
		lcd_data(*text++);
	}	
	
	int a=1;

	ISR(INT4_vect) // 1층 버튼 눌렀을 때
	{
		_delay_ms(30);
		if ((PINE & 0x10) == 0x10)
			return;
			
		if (1-a==-1) // 2층 -> 1층 이동할때 ( a = 2인 경우 )
		{
			lcd_out(0x40, '1');
			lcd_string(0x00,"  DOWN  ");

			PORTB = 0x00; // stby
			TCCR0 = 0x6b; // 6,3fast PWM 5,4 비교매치에서 OCn=0으로 클리어 (0V) 2,1,0 64분주
			PORTB = 0x70; // CCW
			
			OCR0=250;	// 회전
			_delay_ms(500);
			OCR0=0;
		}
		
		else if (1-a==-2) // 3층 -> 1층 이동할때 ( a = 3인 경우 )
		{
			lcd_out(0x40, '1');
			lcd_string(0x00,"  Down  ");

			PORTB = 0x00; // stby
			TCCR0 = 0x6b; // 6,3fast PWM 5,4 비교매치에서 OCn=0으로 클리어 (0V) 2,1,0 64분주
			PORTB = 0x70; // CCW
			
			OCR0=250;	// 회전
			_delay_ms(1100);
			OCR0=0;
		}
		
		lcd_out(0x40, '1');
		lcd_string(0x42,"FLOOR");
		
		a=1;
	}

	ISR(INT5_vect) // 2층 버튼 눌렀을때
	{
		_delay_ms(30);
		if ((PINE & 0x20) == 0x20)
			return;
		
		if (2-a==-1) // 3층 -> 2층 이동할때 ( a = 3인 경우 )
		{
			lcd_out(0x40, '2');
			lcd_string(0x00,"  DOWN  ");

			PORTB = 0x00; // stby
			TCCR0 = 0x6b; // 6,3fast PWM 5,4 비교매치에서 OCn=0으로 클리어 (0V) 2,1,0 64분주
			PORTB = 0x70; // CCW
			
			OCR0=250;	// 회전
			_delay_ms(500);
			OCR0=0;
		}
		
		else if (2-a==1) // 1층 -> 2층 이동할때 ( a = 1인 경우 )
		{
			lcd_out(0x40, '2');
			lcd_string(0x00,"  UP  ");

			PORTB = 0x00; // stby
			TCCR0 = 0x6b; // 6,3fast PWM 5,4 비교매치에서 OCn=0으로 클리어 (0V) 2,1,0 64분주
			PORTB = 0xb0; // CW
			
			OCR0=250;	// 회전
			_delay_ms(500);
			OCR0=0;
		}
		
		lcd_out(0x40, '2');
		lcd_string(0x42,"FLOOR");
		a=2;
	}
	ISR(INT6_vect) // 1칸 내려가고 층수 1 감소
	{
		_delay_ms(30);
		if ((PINE & 0x40) == 0x40)
			return;
		
		if (3-a==1) // 2층 -> 3층 이동할때 ( a = 2인 경우 )
		{
			lcd_out(0x40, '3');
			lcd_string(0x00,"  UP  ");

			PORTB = 0x00; // stby
			TCCR0 = 0x6b; // 6,3fast PWM 5,4 비교매치에서 OCn=0으로 클리어 (0V) 2,1,0 64분주
			PORTB = 0xb0; // CW
			
			OCR0=250;	// 회전
			_delay_ms(500);
			OCR0=0;
		}
		
		else if (3-a==2) // 1층 -> 3층 이동할때 ( a = 1인 경우 )
		{
			lcd_out(0x40, '3');
			lcd_string(0x00,"  UP  " );

			PORTB = 0x00; // stby
			TCCR0 = 0x6b; // 6,3fast PWM 5,4 비교매치에서 OCn=0으로 클리어 (0V) 2,1,0 64분주
			PORTB = 0xb0; // CW
			
			OCR0=250;	// 회전
			_delay_ms(850);
			OCR0=0;
		}
		
		lcd_out(0x40, '3');
		lcd_string(0x42,"FLOOR");
		a=3;
	}

	int main(void)
	{
		DDRA = 0x0E; // E와 RW RS값 출력을 위한 PA3, PA2, PA1의 출력 설정
		DDRB = 0xf0; 
		DDRC = 0xff; // LCD로의 데이터 출력을 위한 포트 C의 출력 설정
		DDRE = 0x00; //스위치 포트 E 입력		
		
		lcd_init();
		_delay_ms(20);

		PORTB = 0x00; // stby
		TCCR0 = 0x6b; // 6,3fast PWM 5,4 비교매치에서 OCn=0으로 클리어 (0V) 2,1,0 64분주
		PORTB = 0xb0; // CW
		SREG |= 0x80; // 글로벌 인터럽트 enable
		EIMSK = 0x70; // int4, int5, int6 인터럽트 허용
		EICRB = 0x2a; // 인터럽트 시점을 하강 엣지로

		while (1)
		{
		}

}
