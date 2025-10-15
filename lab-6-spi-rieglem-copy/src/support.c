#include "stm32f0xx.h"


void nano_wait(unsigned int n) {
    asm( "mov r0,%0\n"
         "repeat: sub r0,#83\n"
         "bgt repeat\n" : : "r"(n) : "r0", "cc");
}


void enable_ports(void) {
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;   // Enable GPIOA
    RCC->AHBENR |= RCC_AHBENR_GPIOCEN;   // Enable GPIOC if using onboard LED
    // Setup OLED1 CS (PA15) and OLED2 CS (PA8) as outputs
    GPIOA->MODER &= ~(GPIO_MODER_MODER15 | GPIO_MODER_MODER8);
    GPIOA->MODER |= (GPIO_MODER_MODER15_0 | GPIO_MODER_MODER8_0);
    GPIOA->ODR |= (1 << 15) | (1 << 8); // CS high by default
}


void init_spi1(void) {
    RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;


    // PA5=SCK, PA7=MOSI
    GPIOA->MODER &= ~(GPIO_MODER_MODER5 | GPIO_MODER_MODER7);
    GPIOA->MODER |= (GPIO_MODER_MODER5_1 | GPIO_MODER_MODER7_1);
    GPIOA->AFR[0] &= ~((0xF << (5*4)) | (0xF << (7*4))); // AF0


    SPI1->CR1 &= ~SPI_CR1_SPE; // disable
    SPI1->CR1 |= SPI_CR1_MSTR; // master
    SPI1->CR2 |= SPI_CR2_SSOE | SPI_CR2_NSSP;
    SPI1->CR1 &= ~SPI_CR1_BR;
    SPI1->CR1 |= SPI_CR1_BR_2 | SPI_CR1_BR_1 | SPI_CR1_BR_0;
    SPI1->CR2 |= SPI_CR2_DS_0 | SPI_CR2_DS_1 | SPI_CR2_DS_2 | SPI_CR2_DS_3;
    SPI1->CR2 &= ~(SPI_CR2_DS_1 | SPI_CR2_DS_2);
    SPI1->CR1 |= SPI_CR1_SPE;  // enable
}


static void spi_write(unsigned int data, int oled) {
    if (oled == 1) {
        GPIOA->ODR |= (1 << 8);    // OLED2 CS high
        GPIOA->ODR &= ~(1 << 15);   // OLED1 CS low
    } else {
        GPIOA->ODR |= (1 << 15);    // OLED1 CS high
        GPIOA->ODR &= ~(1 << 8);   // OLED2 CS low
    }


    while (!(SPI1->SR & SPI_SR_TXE)) {}
    SPI1->DR = data;
    while (SPI1->SR & SPI_SR_BSY) {}


    // Release CS
    if (oled == 1)
        GPIOA->ODR |= (1 << 15);
    else
        GPIOA->ODR |= (1 << 8);
}


void spi_cmd(unsigned int data, int oled) {
    spi_write(data, oled);
}


void spi_data(unsigned int data, int oled) {
    spi_write(data | 0x200, oled);
}


void spi1_init_oled(int oled) {
    nano_wait(1000000);
    spi_cmd(0x38, oled);
    spi_cmd(0x08, oled);
    spi_cmd(0x01, oled);
    nano_wait(2000000);
    spi_cmd(0x06, oled);
    spi_cmd(0x02, oled);
    spi_cmd(0x0C, oled);
}


void spi1_display1(const char *str, int oled) {
    spi_cmd(0x02, oled); // line 1
    while (*str) spi_data((unsigned int)(*str++), oled);
}


void spi1_display2(const char *str, int oled) {
    spi_cmd(0xC0, oled); // line 2
    while (*str) spi_data((unsigned int)(*str++), oled);
}


void display_temp_humidity_dynamic(int temp_hundredths, int hum_hundredths) {
    char buf[17];


    int idx = 0;
    idx += sprintf(buf, "Temp:    %d.%02d C", temp_hundredths/100, temp_hundredths%100);
    spi1_display1(buf, 2);


    idx = sprintf(buf, "Humidity: %d.%02d%%", hum_hundredths/100, hum_hundredths%100);
    spi1_display2(buf, 2);
}


void display_storm_warning(int storm, int temp_hundredths, int hum_hundredths) {
    static int state = 0;  // Keeps track of which message is showing


    if (storm) {
        if (state == 0) {
            spi1_display1(" Storm Warning! ", 1);
            spi1_display2("Clear Equipment!", 1);
            state = 1;
        } else {
        spi1_display1("                ", 1);
        spi1_display2("                ", 1);
            state = 0;
        }
        nano_wait(900000000);  
    } else {
        spi1_display1("       The      ", 1);
        spi1_display2("      HORSE     ", 1);
        state = 0;
    }
}


//display storm function for two screens
/*void display_storm_warning(int storm) {
    if (storm) {
        spi_cmd(0x0C, 2);
        spi1_display1("Storm Warning!", 2);
        spi1_display2("Danger! ", 2);
    } else {
        spi_cmd(0x08, 2);
    }
} */


/*void display_horse(){
spi_cmd(0x0C, 2);
spi1_display1("   The HORSE    ", 2);
spi1_display2("Storm Evaluation", 2);
}*/


/*void display_storm_warning(int storm, int temp_hundredths, int hum_hundredths) {
    static int state = 0;  // Keeps track of which message is showing


    if (storm) {
            spi1_display1(" Storm Warning! ", 1);
            spi1_display2("Clear Equipment!", 1);
    }
    else {
        spi1_display1("   The HORSE    ", 1);
        spi1_display2("Storm Evaluation", 1);
    }
} */



