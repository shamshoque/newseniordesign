#include "stm32f0xx.h"
#include "support.h"
#include "clock.h"
#include <stdint.h> // For Daryle Code


// Daryle Code


void init_usart1_usart5(void) {
    // Enable GPIO Clocks
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN | RCC_AHBENR_GPIOCEN;


    // Configure PA9=TX1, PA10=RX1 for USART1
    GPIOA->MODER &= ~((3<<18) | (3<<20));
    GPIOA->MODER |=  ((2<<18) | (2<<20)); // AF mode
    GPIOA->AFR[1] |= (1<<4) | (1<<8);    // AF1 for PA9, PA10


    // Configure PC12=TX5 (example) for USART5
    GPIOC->MODER &= ~(3<<24);
    GPIOC->MODER |=  (2<<24); // AF mode
    GPIOC->AFR[1] |= (2<<16); // AF2 for PC12


    // Enable USART clocks
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
    RCC->APB1ENR |= RCC_APB1ENR_USART5EN;


    // Disable before config
    USART1->CR1 &= ~USART_CR1_UE;
    USART5->CR1 &= ~USART_CR1_UE;


    // 8N1, oversampling 16
    USART1->CR1 &= ~(USART_CR1_M0 | USART_CR1_M1 | USART_CR1_PCE | USART_CR1_OVER8);
    USART1->CR2 &= ~(USART_CR2_STOP);


    USART5->CR1 &= ~(USART_CR1_M0 | USART_CR1_M1 | USART_CR1_PCE | USART_CR1_OVER8);
    USART5->CR2 &= ~(USART_CR2_STOP);


    // Set baud rate to 115200 assuming 48 MHz clock
    USART1->BRR = 0x1A1;
    USART5->BRR = 0x1A1;


    // Enable transmitter & receiver
    USART1->CR1 |= USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
    USART5->CR1 |= USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;


    // Wait until ready
    while(!(USART1->ISR & USART_ISR_TEACK));
    while(!(USART1->ISR & USART_ISR_REACK));
    while(!(USART5->ISR & USART_ISR_TEACK));
    while(!(USART5->ISR & USART_ISR_REACK));
}


// Send a string via USART
void usart_send_string(USART_TypeDef* usart, const char* str) {
    for(int i=0; str[i]; i++) {
        while(!(usart->ISR & USART_ISR_TXE));
        usart->TDR = str[i];
    }
    while(!(usart->ISR & USART_ISR_TC)); // wait for last byte
}


// Polling receive (blocking)
char usart_receive_char(USART_TypeDef* usart) {
    while(!(usart->ISR & USART_ISR_RXNE));
    return usart->RDR;
}


int main(void) {
    internal_clock();  
    enable_ports();      
    init_spi1();          
    spi1_init_oled(1);  
    spi1_init_oled(2);
    init_usart1_usart5(); // Daryle


   






    int temp = 6436;      // temperature in hundredths of °C
    int hum  = 9673;      // humidity in hundredths of %
    int storm = 1;        // storm flag


    display_temp_humidity_dynamic(temp, hum);
    if(storm == 1)
      {
        // Send "AT" command
    for(volatile int c = 0; c < 8000000; c++);
    usart_send_string(USART1, "AT\r\n");


    // Echo response to USART5
    for(int i = 0; i < 5; i++) {
        char c = usart_receive_char(USART1);
        while(!(USART5->ISR & USART_ISR_TXE));
        USART5->TDR = c;
    }
   
    //for(volatile int c = 0; c < 8000000; c++);
    usart_send_string(USART1, "AT+MODE?\r\n");


    // Echo response to USART5
    for(int i = 0; i < 9; i++) {
        char c = usart_receive_char(USART1);
        while(!(USART5->ISR & USART_ISR_TXE));
        USART5->TDR = c;
    }


    //for(volatile int c = 0; c < 8000000; c++);
    usart_send_string(USART1, "AT+IPR?\r\n");


    // Echo response to USART5
    for(int i = 0; i < 13; i++) {
        char c = usart_receive_char(USART1);
        while(!(USART5->ISR & USART_ISR_TXE));
        USART5->TDR = c;
    }




    //for(volatile int c = 0; c < 8000000; c++);
    usart_send_string(USART1, "AT+BAND?\r\n");


    // Echo response to USART5
    for(int i = 0; i < 17; i++) {
        char c = usart_receive_char(USART1);
        while(!(USART5->ISR & USART_ISR_TXE));
        USART5->TDR = c;
    }


    //for(volatile int c = 0; c < 8000000; c++);
    usart_send_string(USART1, "AT+ADDRESS=69\r\n");


    // Echo response to USART5
    for(int i = 0; i < 5; i++) {
        char c = usart_receive_char(USART1);
        while(!(USART5->ISR & USART_ISR_TXE));
        USART5->TDR = c;
    }


    //for(volatile int c = 0; c < 8000000; c++);
    usart_send_string(USART1, "AT+ADDRESS?\r\n");


    // Echo response to USART5
    for(int i = 0; i < 13; i++) {
        char c = usart_receive_char(USART1);
        while(!(USART5->ISR & USART_ISR_TXE));
        USART5->TDR = c;
    }


    //for(volatile int c = 0; c < 8000000; c++);
    usart_send_string(USART1, "AT+NETWORKID=5\r\n");


    // Echo response to USART5
    for(int i = 0; i < 5; i++) {
        char c = usart_receive_char(USART1);
        while(!(USART5->ISR & USART_ISR_TXE));
        USART5->TDR = c;
    }


    //for(volatile int c = 0; c < 8000000; c++);
    usart_send_string(USART1, "AT+NETWORKID?\r\n");


    // Echo response to USART5
    for(int i = 0; i < 14; i++) {
        char c = usart_receive_char(USART1);
        while(!(USART5->ISR & USART_ISR_TXE));
        USART5->TDR = c;
    }


    //for(volatile int c = 0; c < 8000000; c++);
    usart_send_string(USART1, "AT+CPIN=ECE49022\r\n");


    // Echo response to USART5
    for(int i = 0; i < 5; i++) {
        char c = usart_receive_char(USART1);
        while(!(USART5->ISR & USART_ISR_TXE));
        USART5->TDR = c;
    }


    //for(volatile int c = 0; c < 8000000; c++);
    usart_send_string(USART1, "AT+CPIN?\r\n");


    // Echo response to USART5
    for(int i = 0; i < 16; i++) {
        char c = usart_receive_char(USART1);
        while(!(USART5->ISR & USART_ISR_TXE));
        USART5->TDR = c;
    }


    //for(volatile int c = 0; c < 8000000; c++);
    usart_send_string(USART1, "AT+SEND=69,5,STORM\r\n");


    // Echo response to USART5
    for(int i = 0; i < 5; i++) {
        char c = usart_receive_char(USART1);
        while(!(USART5->ISR & USART_ISR_TXE));
        USART5->TDR = c;
    }
  }
   


    for (;;) {
      display_storm_warning(storm, temp, hum);
    }
}
