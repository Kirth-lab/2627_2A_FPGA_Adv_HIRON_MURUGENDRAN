

#include <stdio.h>

#include <unistd.h> // for usleep
#include "system.h"
#include "altera_avalon_pio_regs.h"
#include "altera_avalon_i2c.h"

#include <math.h>


// macro à utiliser : IOWR_ALTERA_AVALON_PIO_DATA(base,data) => permet d'écrire
// Adresse PIO (base) : PIO_0_BASE 0x30040 (n° de l'emplacement sur le bus du processeur)
// usleep() : delay


/*   ---  MAIN  ---   */

int main (void)
{
	printf("Hello, world!\n");  // OK

	// chenillard();
	//light(7);
	//IOWR_ALTERA_AVALON_PIO_DATA(PIO_0_BASE, 2^7); // Allume la LED 4
	//test_inc();

	bubulle();

}

/*   CHENILLARD   */

void chenillard(void){

	int w = 0;
		useconds_t usec = 100000;

		while (1){
			/* Montée */
			for (int i = 0; i < 10; i ++)
			{
				w = 2*w + 1; // Data pour l'allumage des LEDs

				IOWR_ALTERA_AVALON_PIO_DATA(PIO_0_BASE, w); // prend des valeurs 2^n - 1 pour allumer les LEDs
				usleep(usec);

				if (i == 9){

					/*  Descente  */
					for (int i = 0; i < 10; i ++)
					{
						w = w - (2*w - 1); // Data pour l'allumage des LEDs

						IOWR_ALTERA_AVALON_PIO_DATA(PIO_0_BASE, w); // prend des valeurs 2^n - 1 pour allumer les LEDs
						usleep(usec);

					}
				}
			}
		}
	}


/*   NIVEAU A BULLES   */


float get_inclinaison_roll(int16_t x, int16_t y, int16_t z){
  float inc;
  inc=atan2(y,x)*180/3.14;
  return inc;
}

float get_inclinaison_pitch(int16_t x, int16_t y, int16_t z){
  float inc;
  inc=atan2(-x,sqrt(y*y+z*z))*180/3.14;
  return inc;
}

int get_vitesse(float inc){

	int V ;
	if ( 5< abs(inc) <= 20){V=1;}
	if ( 20< abs(inc) <= 40){V=2;}
	if ( 40< abs(inc) <= 60){V=3;}
	if ( 60< abs(inc) <= 80){V=4;}
	if ( 80< abs(inc) <= 90){V=5;}
	if (0< abs(inc) <= 5){V=0;}
  return V;
}

void light(int n){
  IOWR_ALTERA_AVALON_PIO_DATA(PIO_0_BASE, 2^n);
}

void bubulle(){
  float inc;

  light(4);
  int led_on=4;

  while(1){
    uint8_t rxbuffer[6];
    uint8_t txbuffer[6];
    ALT_AVALON_I2C_DEV_t i2c_dev;

    alt_avalon_i2c_master_tx_rx(&i2c_dev, txbuffer, 1, rxbuffer, 6, ALT_AVALON_I2C_NO_INTERRUPTS);
    int16_t x, y, z;
    x = (rxbuffer[1] << 8) + rxbuffer[0];
    y = (rxbuffer[3] << 8) + rxbuffer[2];
    z = (rxbuffer[5] << 8) + rxbuffer[4];
    //inc=get_inclinaison_pitch(x,y,z);
    inc=20;
    int V = get_vitesse(inc);
    if (V!=0){
      usleep((useconds_t) (1/V)*100000);
      if ((inc > 0) && (led_on !=9)){led_on+=1;light(led_on);}
      if ((inc < 0) && (led_on !=0)){led_on-=1;light(led_on);}
    }
  }
}

test_inc(){
	uint8_t rxbuffer[6];
	uint8_t txbuffer[6];
	ALT_AVALON_I2C_DEV_t i2c_dev;
	float inc;
	    alt_avalon_i2c_master_tx_rx(&i2c_dev, txbuffer, 1, rxbuffer, 6, ALT_AVALON_I2C_NO_INTERRUPTS);
	    int16_t x, y, z;
	    x = (rxbuffer[1] << 8) + rxbuffer[0];
	    y = (rxbuffer[3] << 8) + rxbuffer[2];
	    z = (rxbuffer[5] << 8) + rxbuffer[4];
	    inc = get_inclinaison_pitch(x,y,z);
	    printf("%d,%d,%d \r\n",x,y,z);
}












