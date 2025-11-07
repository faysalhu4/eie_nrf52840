/**
 * @file my_state_machine.c
 * Password Creation/Implementation with SMF
 */

#include <zephyr/smf.h>

#include "LED.h"
#include "BTN.h"
#include "my_state_machine.h"

// FUNCTION PROTOTYPES
// --------------------------------------------------------------------------
static void m0_entry(void* o);
static enum smf_state_result m0_run(void *o);
static void m1_entry(void *o);
static enum smf_state_result m1_run(void *o); 
static void m2_entry(void* o);
static enum smf_state_result m2_run(void *o);
static void m3_entry(void* o);
static enum smf_state_result m3_run(void *o);
// -------------------------------------------------------------------------

// Typedefs
// -------------------------------------------------------------------------
enum led_state_machine_states {
    MODE_0, // Setup Window
    MODE_1, // Set Password Stage
    MODE_2, // Enter Password Stage
    MODE_3, // Verify Password Stage
};

typedef struct {
    struct smf_ctx ctx;
    int password[10];
    int attempt[10];
    int pass_len, attempt_len, match, empty, elapsed;
} lock_state_object_t;

// -------------------------------------------------------------------------

// Local Variables
// -------------------------------------------------------------------------
static const struct smf_state modes[] = {
    [MODE_0] = SMF_CREATE_STATE(m0_entry, m0_run, NULL, NULL, NULL),
    [MODE_1] = SMF_CREATE_STATE(m1_entry, m1_run, NULL, NULL, NULL),
    [MODE_2] = SMF_CREATE_STATE(m2_entry, m2_run, NULL, NULL, NULL),
    [MODE_3] = SMF_CREATE_STATE(m3_entry, m3_run, NULL, NULL, NULL),
};
// -------------------------------------------------------------------------


static lock_state_object_t lock_state_object;

void state_machine_init() {
    smf_set_initial(SMF_CTX(&lock_state_object), &modes[MODE_0]);
}

int state_machine_run() {
    return smf_run_state(SMF_CTX(&lock_state_object));
}   

// Mode 0: Setup Window
static void m0_entry(void* o) {
    lock_state_object.pass_len = 0;
    lock_state_object.attempt_len = 0;
    lock_state_object.match = 1;
    lock_state_object.elapsed = 0;
    lock_state_object.empty = -1;

    // Reset stored arrays
    int j;
    for (j = 0; j < 10; j++) {
        lock_state_object.password[j] = lock_state_object.empty;
        lock_state_object.attempt[j] = lock_state_object.empty;
      }
    LED_set(LED3, LED_ON);
    LED_set(LED0, LED_OFF);
    LED_set(LED1, LED_OFF);
    LED_set(LED2, LED_OFF);

    printk("\nPress BTN3 to set a new password\n");
}

static enum smf_state_result m0_run(void* o) {

    if (BTN_check_clear_pressed(BTN3)) {
        lock_state_object.elapsed = 0;
        smf_set_state(SMF_CTX(&lock_state_object), &modes[MODE_1]);
    }

    // 10s Window To Initialize Password Setup
    if (lock_state_object.elapsed > 10000) {
        lock_state_object.elapsed = 0;
        printk("TIMEOUT");
        smf_set_state(SMF_CTX(&lock_state_object), &modes[MODE_0]);
        }
    
    lock_state_object.elapsed++;
    
    return SMF_EVENT_HANDLED;
}


// Mode 1: Set Password
static void m1_entry(void* o) {
    printk("\nSet Password: ");
    LED_set(LED3, LED_OFF);  
}

static enum smf_state_result m1_run(void* o) {

    // safety: max 10 digits
    if (lock_state_object.pass_len >= 10) 
        smf_set_state(SMF_CTX(&lock_state_object), &modes[MODE_2]);

    if (BTN_check_clear_pressed(BTN0)) {
        lock_state_object.password[lock_state_object.pass_len] = 0;
        printk("0");
        lock_state_object.pass_len++;
        LED_toggle(LED0);
        k_msleep(150);
        LED_toggle(LED0);
      } 
    else if (BTN_check_clear_pressed(BTN1)) {
        lock_state_object.password[lock_state_object.pass_len] = 1;
        printk("1");
        lock_state_object.pass_len++;
        LED_toggle(LED1);
        k_msleep(150);
        LED_toggle(LED1);
    } 
    else if (BTN_check_clear_pressed(BTN2)) {
        lock_state_object.password[lock_state_object.pass_len] = 2;
        printk("2");
        lock_state_object.pass_len++;
        LED_toggle(LED2);
        k_msleep(150);
        LED_toggle(LED2);
    } 
    else if (BTN_check_clear_pressed(BTN3)) {
        // finish password entry
        smf_set_state(SMF_CTX(&lock_state_object), &modes[MODE_2]);
    }

    return SMF_EVENT_HANDLED;
}


// Mode 2: Enter Password
static void m2_entry(void* o) {
    printk("\nEnter Password: ");
    LED_set(LED0, LED_ON);
}

static enum smf_state_result m2_run(void *o) {

    // safety: max 10 digits
    if (lock_state_object.attempt_len >= 10) {
        smf_set_state(SMF_CTX(&lock_state_object), &modes[MODE_3]);
    }

    if (BTN_check_clear_pressed(BTN0)) {
        lock_state_object.attempt[lock_state_object.attempt_len] = 0;
        printk("0");
        lock_state_object.attempt_len++;
        LED_toggle(LED0);
        k_msleep(150);
        LED_toggle(LED0);
    } 
    else if (BTN_check_clear_pressed(BTN1)) {
        lock_state_object.attempt[lock_state_object.attempt_len] = 1;
        printk("1");
        lock_state_object.attempt_len++;
        LED_toggle(LED1);
        k_msleep(150);
        LED_toggle(LED1);
    } 
    else if (BTN_check_clear_pressed(BTN2)) {
        lock_state_object.attempt[lock_state_object.attempt_len] = 2;
        printk("2");
        lock_state_object.attempt_len++;
        LED_toggle(LED2);
        k_msleep(150);
        LED_toggle(LED2);
    } 
    else if (BTN_check_clear_pressed(BTN3)) {
        // finish password attempt entry
        smf_set_state(SMF_CTX(&lock_state_object), &modes[MODE_3]);
    }
    
    return SMF_EVENT_HANDLED;

}


// Mode 3: Verify Password
static void m3_entry(void* o) {
    LED_set(LED0, LED_OFF);

    int j;

    if (lock_state_object.attempt_len != lock_state_object.pass_len) {
        lock_state_object.match = 0;
    } 

    else {
        for (j = 0; j < lock_state_object.pass_len; j++) {
            if (lock_state_object.password[j] != lock_state_object.attempt[j]) {
                lock_state_object.match = 0;
                break;
            }
        }
    }

    if (lock_state_object.match) 
        printk("\nCorrect!\n");
    else       
        printk("\nIncorrect!\n");

    // wait for any button press to restart cycle
    printk("\nPress any button to continue\n");
}
// for restarting cycle
static enum smf_state_result m3_run(void *o) {
  
    if (BTN_check_clear_pressed(BTN3) ||
        BTN_check_clear_pressed(BTN2) ||
        BTN_check_clear_pressed(BTN1) ||
        BTN_check_clear_pressed(BTN0)) 
    {
            smf_set_state(SMF_CTX(&lock_state_object), &modes[MODE_0]);
    }

    return SMF_EVENT_HANDLED;
}

