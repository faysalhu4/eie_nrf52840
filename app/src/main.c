/*
 * main.c
 */

#include <zephyr/kernel.h>

#include "BTN.h"
#include "LED.h"

#define SLEEP_MS 1

int main(void) {
  int counter = 0, bit0, bit1, bit2, bit3;

  if (0 > BTN_init())
    return 0;
  if (0 > LED_init())
    return 0;

  while(1) {
    if (BTN_check_clear_pressed(BTN0)) {
      counter++;
      if (counter >= 16) {
        counter = 0;
      }
      bit0 = (counter % 2); 
      bit1 = (counter / 2) % 2; 
      bit2 = (counter / 4) % 2;
      bit3 = (counter / 8) % 2;

      if (bit0) {
        LED_set(LED0, LED_ON); }
      else {
        LED_set(LED0, LED_OFF);
        }
      if (bit1) {
        LED_set(LED1, LED_ON); }
      else {
        LED_set(LED1, LED_OFF);
        }
      if (bit2) { 
        LED_set(LED2, LED_ON); }
      else {
        LED_set(LED2, LED_OFF);
        }
      if (bit3) {
        LED_set(LED3, LED_ON); }
      else {
        LED_set(LED3, LED_OFF);
        }

      }
    
    k_msleep(SLEEP_MS);
  }
  return 0;
}



