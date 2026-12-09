#include "sys/alt_stdio.h"
#include "system.h"
#include "altera_avalon_pio_regs.h"
#include "altera_avalon_i2c.h"
#include <unistd.h>
#include <stdio.h>

// Adresses et Registres de l'ADXL345
// D'après la datasheet : 0x1D si ALT ADDRESS est High, 0x53 si Low.
#define ADXL345_ADDR    0x53
#define REG_DEVID       0x00
#define REG_POWER_CTL   0x2D
#define REG_DATAX0      0x32

int main() {
    alt_putstr("Demarrage du Niveau a Bulle I2C...\n");

    ALT_AVALON_I2C_DEV_t *i2c_dev = alt_avalon_i2c_open(I2C_0_NAME);

    if (!i2c_dev) {
        alt_putstr("Erreur: Impossible d'ouvrir l'I2C\n");
        return -1;
    }

    // 2. Configuration de l'adresse cible
    alt_avalon_i2c_master_target_set(i2c_dev, ADXL345_ADDR);

    alt_u8 tx_devid = REG_DEVID;
    alt_u8 rx_devid = 0x00;

    ALT_AVALON_I2C_STATUS_CODE status;

    status = alt_avalon_i2c_master_tx_rx(i2c_dev, &tx_devid, 1, &rx_devid, 1, ALT_AVALON_I2C_NO_INTERRUPTS);

    if (status != ALT_AVALON_I2C_SUCCESS) {
        alt_putstr("Erreur I2C lors de la lecture DEVID.\n");
        printf("Status Code: %d\n", status);
    } else {
        printf("Device ID lu: 0x%X (Attendu: 0xE5)\n", rx_devid);
    }


    alt_u8 power_cmd[2];
    power_cmd[0] = REG_POWER_CTL;
    power_cmd[1] = 0x08; // Measure bit

    alt_avalon_i2c_master_tx(i2c_dev, power_cmd, 2, ALT_AVALON_I2C_NO_INTERRUPTS);

    alt_16 x_acc;
    alt_16 y_acc;
    alt_16 z_acc;
    alt_u16 led_pattern;

    alt_u8 tx_buffer[1];
    alt_u8 rx_buffer[6];

    while (1) {
        tx_buffer[0] = REG_DATAX0;

        status = alt_avalon_i2c_master_tx_rx(i2c_dev, tx_buffer, 1, rx_buffer, 6, ALT_AVALON_I2C_NO_INTERRUPTS);

        if (status == ALT_AVALON_I2C_SUCCESS) {
            x_acc = (alt_16)((rx_buffer[1] << 8) | rx_buffer[0]);
            y_acc = (alt_16)((rx_buffer[3] << 8) | rx_buffer[2]);
            z_acc = (alt_16)((rx_buffer[5] << 8) | rx_buffer[4]);


             printf("X: %d  Y: %d   Z : %d \n", x_acc,y_acc,z_acc);



            led_pattern = 0;

            if      (x_acc > 150) led_pattern = 0x001; // Penche très à droite
            else if (x_acc > 100)  led_pattern = 0x002;
            else if (x_acc > 60)   led_pattern = 0x004;
            else if (x_acc > 30)   led_pattern = 0x008;
            else if (x_acc > 10)  led_pattern = 0x010;
            else if (x_acc > -10)  led_pattern = 0x030; // CENTRE (PLAT) - 2 LEDs allumées
            else if (x_acc > -30) led_pattern = 0x020;
            else if (x_acc > -60) led_pattern = 0x040;
            else if (x_acc > -100)led_pattern = 0x080;
            else if (x_acc > -150)led_pattern = 0x100;
            else                  led_pattern = 0x200; // Penche très à gauche

            // Écriture sur les LEDs
            IOWR_ALTERA_AVALON_PIO_DATA(PIO_0_BASE, led_pattern);
        } else {
            alt_putstr("Erreur lecture data\n");
        }


    }

    return 0;}
