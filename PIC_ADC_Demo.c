#include <xc.h>
#include <stdio.h>

#define _XTAL_FREQ 20000000

// Configuration Bits
#pragma config FOSC = HS 
#pragma config WDTE = OFF
#pragma config PWRTE = ON
#pragma config BOREN = ON
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

void UART_Init()
{
    TRISC6 = 0;
    TRISC7 = 1;

    BRGH = 1;
    SPBRG = 129;      // 9600 baud @20MHz

    SYNC = 0;
    SPEN = 1;
    TXEN = 1;
}

void UART_Write(char data)
{
    while(!TXIF);
    TXREG = data;
}

void UART_String(char *str)
{
    while(*str)
    {
        UART_Write(*str++);
    }
}

void ADC_Init()
{
    ADCON0 = 0x41;    // AN0, ADC ON
    ADCON1 = 0x80;    // Right justified, Fosc/32
}

unsigned int ADC_Read()
{
    GO_nDONE = 1;

    while(GO_nDONE);

    return ((ADRESH << 8) + ADRESL);
}

void main()
{
    char buffer[20];
    unsigned int adc_value;

    UART_Init();
    ADC_Init();

    while(1)
    {
        adc_value = ADC_Read();

        sprintf(buffer, "ADC=%u\r\n", adc_value);
        UART_String(buffer);

        __delay_ms(500);
    }
}