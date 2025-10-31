/*
 * main.c
 */

#include <zephyr/kernel.h>
#include "BTN.h"
#include "LED.h"

int main(void) {

  int password[10];
  int attempt[10];
  int match = 1;
  int empty = -1;
  int j;
  int pass_len, attempt_len;
  int mode = 0;  // 0: setup window, 1: set password, 2: enter password, 3: verify

  // Initialize button and LED APIs
  if (0 > BTN_init()) return 0;
  if (0 > LED_init()) return 0;

  while (1) {

    // MODE 0:  Password setup window (LED3 on for 10s)
    if (mode == 0) {
      pass_len = 0;
      attempt_len = 0;
      match = 1;

      // Reset stored arrays
      for (j = 0; j < 10; j++) {
        password[j] = empty;
        attempt[j] = empty;
      }

      LED_set(LED3, LED_ON);
      printk("\nPress BTN3 to set a new password\n");

      int elapsed = 0;

      while (elapsed < 10000) {

        if (BTN_check_clear_pressed(BTN3)) {
          mode = 1;
          while (BTN_is_pressed(BTN3)) k_msleep(50);
          break;
        }
        k_msleep(20);
        elapsed += 20;
      }

      LED_set(LED3, LED_OFF);
    }

  // MODE 1:  Set password
  while (mode == 1) {
    printk("\nSet Password: ");

    while (mode == 1) {
      k_msleep(30);   // small poll delay

      if (BTN_check_clear_pressed(BTN0)) {
        password[pass_len] = 0;
        printk("0");
        pass_len++;
      } 
      else if (BTN_check_clear_pressed(BTN1)) {
        password[pass_len] = 1;
        printk("1");
        pass_len++;
      } 
      else if (BTN_check_clear_pressed(BTN2)) {
        password[pass_len] = 2;
        printk("2");
        pass_len++;
      } 
      else if (BTN_check_clear_pressed(BTN3)) {
        // finish password entry
        mode = 2;
        while (BTN_is_pressed(BTN3)) k_msleep(50);
        break;
      }

      // safety: max 10 digits
      if (pass_len >= 10) {
        mode = 2;
        break;
      }
    }
  }


  // MODE 2:  Enter password (locked state)

  while (mode == 2) {
    LED_set(LED0, LED_ON);
    printk("\nEnter Password: ");

    while (mode == 2) {
      k_msleep(30);

      if (BTN_check_clear_pressed(BTN0)) {
        attempt[attempt_len] = 0;
        printk("0");
        attempt_len++;
      } 
      else if (BTN_check_clear_pressed(BTN1)) {
        attempt[attempt_len] = 1;
        printk("1");
        attempt_len++;
      } 
      else if (BTN_check_clear_pressed(BTN2)) {
        attempt[attempt_len] = 2;
        printk("2");
        attempt_len++;
      } 
      else if (BTN_check_clear_pressed(BTN3)) {
        mode = 3;   // verification
        while (BTN_is_pressed(BTN3)) k_msleep(50);
        break;
      }

      if (attempt_len >= 10) {
        mode = 3;
        break;
      }
    }
  }

    // MODE 3:  Verify entered password
    while (mode == 3) {
      LED_set(LED0, LED_OFF);

      if (attempt_len != pass_len) {
        match = 0;
      } 
      else {
        for (j = 0; j < pass_len; j++) {
          if (password[j] != attempt[j]) {
            match = 0;
            break;
          }
        }
      }

      if (match) 
        printk("\nCorrect!\n");
      else       
        printk("\nIncorrect!\n");

      // wait for any button to restart cycle
      printk("\nPress any button to continue\n");
      while (1) {
        k_msleep(200);
        if (BTN_check_clear_pressed(BTN3) ||
            BTN_check_clear_pressed(BTN2) ||
            BTN_check_clear_pressed(BTN1) ||
            BTN_check_clear_pressed(BTN0)) {
          mode = 0;
          k_msleep(300);
          break;
        }
      }
    }
  }
  return 0;
}
