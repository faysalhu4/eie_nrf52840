/*
 * @file state_machine.c
 */

#include <zephyr/kernel.h>
#include <zephyr/smf.h>
#include <zephyr/sys/printk.h>

#include "BTN.h"
#include "LED.h"
#include "state_machine.h"


// FUNCTION PROTOTYPES 
// ----------------------------------------------------
static void enter_char_entry(void *o);
static enum smf_state_result enter_char_run(void *o);

static void build_string_entry(void *o);
static enum smf_state_result build_string_run(void *o);

static void finalize_entry(void *o);
static enum smf_state_result finalize_run(void *o);

static void standby_entry(void *o);
static enum smf_state_result standby_run(void *o);

static char binary_to_ascii(int binary[8]); 
// ----------------------------------------------------


// Typedefs
// ----------------------------------------------------
enum states {
    STATE_ENTER_CHAR,
    STATE_BUILD_STRING,
    STATE_FINALIZE,
    STATE_STANDBY,
};

typedef struct {
    struct smf_ctx ctx;
    int elapsed1, elapsed2, elapsed3;
    int sby_counter, sby_prev_state;
    int duty_cycle, duty_cycle_status;
    int binary[8];
    int char_counter, string_counter;
    char string[25];

} state_object_t; 
// ----------------------------------------------------


// Local Variables
// ----------------------------------------------------
static const struct smf_state modes[] = {
    [STATE_ENTER_CHAR] = SMF_CREATE_STATE(enter_char_entry, enter_char_run, NULL, NULL, NULL),
    [STATE_BUILD_STRING] = SMF_CREATE_STATE(build_string_entry, build_string_run, NULL, NULL, NULL),
    [STATE_FINALIZE] = SMF_CREATE_STATE(finalize_entry, finalize_run, NULL, NULL, NULL),
    [STATE_STANDBY] = SMF_CREATE_STATE(standby_entry, standby_run, NULL, NULL, NULL),
};
// ----------------------------------------------------

static state_object_t state_object; 

void state_machine_init() {
    state_object.string_counter = 0;
    k_msleep(3000);
    printk("\n*8-Bit Binary To ASCII Converter*\n");
    printk("24 character limit\n");
    printk("\nTo Delete Current Bits Press: (BTN 3)");
    printk("\nTo Save Current Bits Press: (BTN 4)");
    smf_set_initial(SMF_CTX(&state_object), &modes[STATE_ENTER_CHAR]); 
}

int state_machine_run() {
    return smf_run_state(SMF_CTX(&state_object));
}

static char binary_to_ascii(int binary[8])
{
    int decimal = 0;
    int weights[8] = {128, 64, 32, 16, 8, 4, 2, 1};

    for (int i = 0; i < 8; i++) 
        if (binary[i] == 1) {
            decimal += weights[i];
        }

    return (char)decimal;
}


// Mode 1: ENTER CHAR

static void enter_char_entry(void *o) 
{
    LED_set(LED2, LED_ON);
    LED_set(LED1, LED_OFF);
    LED_set(LED3, LED_OFF);
    LED_set(LED0, LED_OFF);

    state_object.elapsed1 = 0;
    state_object.sby_counter = 0;
    state_object.char_counter = 0;
    printk("\nENTER CHAR: ");
}

static enum smf_state_result enter_char_run(void *o) 
{
    
    // Blink rate 1 Hz
    if (state_object.elapsed1 > 500) {
        state_object.elapsed1 = 0;
        LED_toggle(LED2);
    }

    // Standby detection
    if (BTN_is_pressed(BTN0) && BTN_is_pressed(BTN1)) {
        state_object.sby_counter++; 
    }
    else {
        state_object.sby_counter = 0; }

    if (3000 <= state_object.sby_counter) {
        state_object.sby_counter = 0;
        state_object.sby_prev_state = STATE_ENTER_CHAR;
        smf_set_state(SMF_CTX(&state_object), &modes[STATE_STANDBY]);
    }

    if (BTN_check_clear_pressed(BTN0) && state_object.char_counter < 8) 
    {
        state_object.binary[state_object.char_counter] = 0;
        printk("0");
        state_object.char_counter++;
        LED_toggle(LED0);
        k_msleep(175);
        LED_toggle(LED0);
    }

    if (BTN_check_clear_pressed(BTN1) && state_object.char_counter < 8) 
    {
        state_object.binary[state_object.char_counter] = 1;
        printk("1");
        state_object.char_counter++;
        LED_toggle(LED1);
        k_msleep(175);
        LED_toggle(LED1);
    }

    if (BTN_check_clear_pressed(BTN2)) 
    {
        printk("\n\n*Bits Deleted*");
        printk("\n\nENTER CHAR: ");
        for (int i = 0; i < 8; i++) {
            state_object.binary[i] = 0; 
        }
        state_object.char_counter = 0;
    }

    if (BTN_check_clear_pressed(BTN3) && state_object.char_counter == 8 && state_object.string_counter < 24) 
    {
        char ascii = binary_to_ascii(state_object.binary);
        state_object.string[state_object.string_counter] = ascii;
        for (int i = 0; i < 8; i++) {
            state_object.binary[i] = 0; 
        }
        state_object.string[state_object.string_counter + 1] = '\0';
        state_object.char_counter = 0;
        state_object.string_counter++;
        printk("\n\n*Saved Character*\n");
        smf_set_state(SMF_CTX(&state_object), &modes[STATE_BUILD_STRING]);
    }

    state_object.elapsed1++;
    return SMF_EVENT_HANDLED;
}


// Mode 2: BUILD STRING

static void build_string_entry(void *o)
{   
    LED_set(LED2, LED_ON);
    LED_set(LED1, LED_OFF);
    LED_set(LED3, LED_OFF);
    LED_set(LED0, LED_OFF);

    state_object.elapsed2 = 0;
    printk("\nTo Enter Another Character Press: (BTN 1 or BTN 2)\n");
    printk("To Delete The Current String: '%s' Press: (BTN 3)", state_object.string);
    printk("\nTo Save The Current String: '%s' Press: (BTN 4)", state_object.string);
}

static enum smf_state_result build_string_run(void *o)
{
    // Blink rate 4 Hz
    if (state_object.elapsed2 > 125) {
        state_object.elapsed2 = 0;
        LED_toggle(LED2);
    }

    // Standby detection
    if (BTN_is_pressed(BTN0) && BTN_is_pressed(BTN1)) 
    {
        state_object.sby_counter++; 
    }
    else {
        state_object.sby_counter = 0; }

    if (3000 <= state_object.sby_counter) 
    {
        state_object.sby_counter = 0;
        state_object.sby_prev_state = STATE_ENTER_CHAR;
        smf_set_state(SMF_CTX(&state_object), &modes[STATE_STANDBY]);
    }


    if (BTN_check_clear_pressed(BTN0) || BTN_check_clear_pressed(BTN1)) 
    {
        smf_set_state(SMF_CTX(&state_object), &modes[STATE_ENTER_CHAR]);
    }
    
    if (BTN_check_clear_pressed(BTN2)) 
    {
        for (int i = 0; i < 25; i++) {
            state_object.string[i] = '\0';
        }
        state_object.string_counter = 0;
        printk("\n\n*Deleted String*\n");
        smf_set_state(SMF_CTX(&state_object), &modes[STATE_ENTER_CHAR]);
    }

    if (BTN_check_clear_pressed(BTN3)) {
        printk("\n\n*Saved String*\n");
        smf_set_state(SMF_CTX(&state_object), &modes[STATE_FINALIZE]);
    } 

    state_object.elapsed2++;

    return SMF_EVENT_HANDLED;
}


// Mode 3: FINALIZE STRING

static void finalize_entry(void *o){

    LED_set(LED2, LED_ON);
    LED_set(LED0, LED_OFF);
    LED_set(LED3, LED_OFF);
    LED_set(LED1, LED_OFF);

    state_object.elapsed3 = 0;
    printk("\nTo Delete The String: '%s' Press: (BTN 3)", state_object.string);
    printk("\nTo FInalize The String: '%s' Press: (BTN 4)", state_object.string);
}

static enum smf_state_result finalize_run(void *o)
{
    // Blink rate 16 Hz
    if (state_object.elapsed3 > 31) {
        state_object.elapsed3 = 0;
        LED_toggle(LED2);
    }

    // Standby detection
    if (BTN_is_pressed(BTN0) && BTN_is_pressed(BTN1)) 
    {
        state_object.sby_counter++; 
    }

    else {
        state_object.sby_counter = 0; }

    if (3000 <= state_object.sby_counter) 
    {
        state_object.sby_counter = 0;
        state_object.sby_prev_state = STATE_ENTER_CHAR;
        smf_set_state(SMF_CTX(&state_object), &modes[STATE_STANDBY]);
    }


    if (BTN_check_clear_pressed(BTN2)) 
    {
        for (int i = 0; i < 25; i++) {
            state_object.string[i] = '\0';
        }
        state_object.string_counter = 0;
        printk("\n*Deleted String");
        smf_set_state(SMF_CTX(&state_object), &modes[STATE_ENTER_CHAR]);
    }

    if (BTN_check_clear_pressed(BTN3)) 
    {
        printk("\n*FINALIZED STRING*: %s\n", state_object.string);
        for (int i = 0; i < 25; i++) {
            state_object.string[i] = '\0';
        }
        state_object.string_counter = 0;
        smf_set_state(SMF_CTX(&state_object), &modes[STATE_ENTER_CHAR]);

    }

    state_object.elapsed3++;
    return SMF_EVENT_HANDLED;
}


// MODE 4: STANDBY 

static void standby_entry(void *o)
{   
    printk("\n\n *STANDBY* \n");
    state_object.duty_cycle = 0;
    state_object.duty_cycle_status = 0;

    LED_set(LED0, LED_OFF);
    LED_set(LED1, LED_OFF);
    LED_set(LED2, LED_OFF);
    LED_set(LED3, LED_OFF);
}

static enum smf_state_result standby_run(void *o){

    // return to previous state
    if (BTN_check_clear_pressed(BTN0) || 
        BTN_check_clear_pressed(BTN1) || 
        BTN_check_clear_pressed(BTN2) || 
        BTN_check_clear_pressed(BTN3))
        {
            smf_set_state(SMF_CTX(&state_object), &modes[state_object.sby_prev_state]);
            return SMF_EVENT_HANDLED;
        }

    if (state_object.duty_cycle == 10000) {
        state_object.duty_cycle_status = 1;
    }
    if (state_object.duty_cycle == 0) {
        state_object.duty_cycle_status = 0;
    }

    LED_pwm(LED0, state_object.duty_cycle/100);
    LED_pwm(LED1, state_object.duty_cycle/100);
    LED_pwm(LED2, state_object.duty_cycle/100);
    LED_pwm(LED3, state_object.duty_cycle/100);

    if (state_object.duty_cycle_status) {
        state_object.duty_cycle--;
    }
    else {
        state_object.duty_cycle++;
    }

    return SMF_EVENT_HANDLED;
}   