#include <stdbool.h>

#include "esp_rom_sys.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "dht11.h"
int a = 4;
void start()
{
    gpio_set_direction(a,GPIO_MODE_OUTPUT);
    gpio_set_level(a,0);
    vTaskDelay(pdMS_TO_TICKS(20));
    gpio_set_level(a,1);
    esp_rom_delay_us(30); //32->30
    gpio_set_direction(a,GPIO_MODE_INPUT);
    gpio_set_pull_mode(a,GPIO_PULLUP_ONLY);
}
bool dht11response() // 
{
    gpio_set_direction(a,GPIO_MODE_INPUT);
    gpio_set_pull_mode(a,GPIO_PULLUP_ONLY);
    int time = 0;
    //printf("DHT11 sendx`ing value %d",gpio_get_level(a));
    while(gpio_get_level(a)==1)
    {
        //printf("DHT11 sending value %d\ntime %d\n",gpio_get_level(a),time);
        esp_rom_delay_us(1);
        time++;
        if (time>100)//60->100
        {
            printf("Error in DHT11 response function\n");
            return 0;
            //break;
        }
    }
    //printf("The output value %d",gpio_get_level(a));
    //this loop is used to check if the DHT11 is sending 0 or 1. If it is sending 0 then the loop will run for 26-28us and if it is sending 1 then the loop will run for 70us.
    time = 0;
    while(gpio_get_level(a)==0)
    {
        if (time > 100)//60->100
        {
            printf("Error DTH11 took more time in sending '0'\n");
            return 0;
        }
        esp_rom_delay_us(1);
        time++;
    }
    time = 0;
    while(gpio_get_level(a)==1)
    {
        esp_rom_delay_us(1);
        time++;
        if(time>100)//60->100
        {
            printf("Error DHT11 took more time in sending '1'\n");
            return 0;
        }
    }
    return 1;
}


bool bitreading()
{
    int time=0;
    while(gpio_get_level(a)==0) //The bit will only be read if the signal is low at first
    {
        esp_rom_delay_us(1);
        time++;
        if(time>80)//50->80->100
        {
            printf("Error in Start transmission signal\n");
            return false;
        }
    }
    printf("Time= %d",time);
    time=0;
    printf("Time after setting 0= %d",time);
    while (gpio_get_level(a)==1)
    {
        //printf("Time= %d",time);
        esp_rom_delay_us(1);
        time++;
        if(time>100)//80->100
        {
            printf("Error in reading bit '1'\n");
            return false;
        }
    }
    if (time<40)//30->40
    {
        return 0;
    }
    return 1;
}
uint8_t byte_to_bit()
{
    uint8_t bit=0;//00000000->0 

    for (int i=0;i<8;i++)
    {
        bit=bit<<1;
        bit=bit|bitreading();
    }
    //printf("The obtained value is: %d",bit);
    return bit;
}
void hntcalc()
{
    uint8_t x[5],sum;
    for(int i=0;i<5;i++)
    {
        x[i]=byte_to_bit();
    }
    sum=0xff & (x[0]+x[1]+x[2]+x[3]);
    printf("Check Sum (Process): %d\nCalculated Sum: %d\n",x[4],sum);
    printf("Humidity: %d.%d\n",x[0],x[1]);
    printf("Temperature: %d.%d\n",x[2],x[3]);
}

