#ifndef SUPPORT_H
#define SUPPORT_H


#include "stm32f0xx.h"
#include <stdint.h>
#include <stdio.h>  


void nano_wait(unsigned int n);
void enable_ports(void);
void init_spi1(void);
void spi1_init_oled(int oled);  // 1 for OLED1, 2 for OLED2
void spi_cmd(unsigned int data, int oled);
void spi_data(unsigned int data, int oled);
void spi1_display1(const char *str, int oled);
void spi1_display2(const char *str, int oled);


//New Functions
void display_temp_humidity_dynamic(int temp_hundredths, int hum_hundredths);
void display_storm_warning(int storm, int temp_hundredths, int hum_hundredths);

#endif



