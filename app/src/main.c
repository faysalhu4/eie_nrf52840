/*
 * main.c
 */

#include <zephyr/kernel.h>

#include "BTN.h"
#include "LED.h"

int main(void) {

  int c1 = 0, c2 = 0, c3 = 0;

  //pass = btn0 twice then btn2 once

  if (0 > BTN_init()) {
    return 0; }
  if (0 > LED_init()) {
    return 0; }

  while(1) {
    k_msleep(100);

    // locked stage
    LED_set(LED0, LED_ON);
    if (BTN_check_clear_pressed(BTN0)) {
      c1++;
    }
    if (BTN_check_clear_pressed(BTN1)) {
      c2++; 
    }
    if (BTN_check_clear_pressed(BTN2)) {
      c3++;
    }
    if (BTN_check_clear_pressed(BTN3)) {      // password enter key
      // waiting stage
      LED_set(LED0, LED_OFF);

      if (2 == c1 && 1 == c3)
        printk("Correct!");

      else {
        printk("Incorrect!");
      }

      while (BTN_is_pressed(BTN3)) {
        k_msleep(10);
      }

      while(1) {
        if (BTN_check_clear_pressed(BTN3) || 
          BTN_check_clear_pressed(BTN2) || 
          BTN_check_clear_pressed(BTN1) || 
          BTN_check_clear_pressed(BTN0)) {
        c1 = c2 = c3 = 0;
        break; 
          }
      k_msleep(10);
      }
    
    
    }

  }
  return 0;
}



