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
    int elapsed1;
    int sby_counter;
    int sby_prev_state;
    int duty_cycle;
    int duty_cycle_status;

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
    smf_set_initial_(SMF_CTX(&state_object), &modes[STATE_ENTER_CHAR]); 
}

int state_machine_run() {
    return smf_run_state(SMF_CTX(&state_object));
}


// Mode 1: ENTER CHAR

static void enter_char_entry(void *o) 
{
    LED_set(LED2, LED_ON);
    state_object.elapsed1 = 0;
    state_object.sby_counter = 0;
}

static enum smf_state_result enter_char_run(void *o) 
{
    
    // Blink rate 1 Hz
    if (state_object.elapsed1 > 500) {
        state_object.elapsed1 = 0;
        LED_toggle(LED2);
    }

    // Standby detection
    if (BTN_check_pressed(BTN0) && BTN_check_pressed (BTN1))
        state_object.sby_counter++;
    else {
        state_object.sby_counter = 0; }

    if (3000 <= state_object.sby_counter) {
        state_object.sby_counter = 0;
        state_object.sby_prev_state = STATE_ENTER_CHAR;
        smf_set_state(SMF_CTX(&state_object), &modes[STATE_STANDBY]);
    }


    state_object.elapsed1++;
    return SMF_EVENT_HANDLED;
}


// Mode 2: BUILD STRING

static void build_string_entry(void *o)
{


}

static enum smf_state_result build_string_run(void *o)
{


    // Standby detection
    if (BTN_check_pressed(BTN0) && BTN_check_pressed (BTN1))
        state_object.sby_counter++;
    else {
        state_object.sby_counter = 0; }

    if (3000 <= state_object.sby_counter) {
        state_object.sby_counter = 0;
        state_object.sby_prev_state = STATE_BUILD_STRING;
        smf_set_state(SMF_CTX(&state_object), &modes[STATE_STANDBY]);
    }

    return SMF_EVENT_HANDLED;
}


// Mode 3: FINALIZE STRING

static void finalize_entry(void *o){


}

static enum smf_state_result finalize_run(void *o)
{


    // Standby detection
    if (BTN_check_pressed(BTN0) && BTN_check_pressed (BTN1))
        state_object.sby_counter++;
    else {
        state_object.sby_counter = 0; }

    if (3000 <= state_object.sby_counter) {
        state_object.sby_counter = 0;
        state_object.sby_prev_state = STATE_FINALIZE;
        smf_set_state(SMF_CTX(&state_object), &modes[STATE_STANDBY]);
    }

    return SMF_EVENT_HANDLED;
}


// MODE 4: STANDBY 

static void standby_entry(void *o)
{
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