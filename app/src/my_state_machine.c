/**
 * @file my_state_machine.c
 * for l5 ex2 (based on state diagram)
 */

#include <zephyr/smf.h>

#include "LED.h"
#include "BTN.h"
#include "my_state_machine.h"

// FUNCTION PROTOTYPES
// --------------------------------------------------------------------------
static void s0_entry(void* o);
static void s0_exit(void* o);
static enum smf_state_result s0_run(void *o);
static void s1_entry(void *o);
static void s1_exit(void* o);
static enum smf_state_result s1_run(void *o); 
static void s2_entry(void* o);
static void s2_exit(void* o);
static enum smf_state_result s2_run(void *o);
static void s3_entry(void* o);
static void s3_exit(void* o);
static enum smf_state_result s3_run(void *o);
static void s4_entry(void* o);
static void s4_exit(void* o);
static enum smf_state_result s4_run(void *o);

// -------------------------------------------------------------------------

// Typedefs
// -------------------------------------------------------------------------
enum led_state_machine_states {
    S0_STATE,
    S1_STATE,
    S2_STATE,
    S3_STATE,
    S4_STATE
};

typedef struct {
    struct smf_ctx ctx;
} led_state_object_t;

// -------------------------------------------------------------------------

// Local Variables
// -------------------------------------------------------------------------
static const struct smf_state led_states[] = {
    [S0_STATE] = SMF_CREATE_STATE(s0_entry, s0_run, s0_exit, NULL, NULL),
    [S1_STATE] = SMF_CREATE_STATE(s1_entry, s1_run, s1_exit, NULL, NULL),
    [S2_STATE] = SMF_CREATE_STATE(s2_entry, s2_run, s2_exit, NULL, NULL),
    [S3_STATE] = SMF_CREATE_STATE(s3_entry, s3_run, s3_exit, NULL, NULL),
    [S4_STATE] = SMF_CREATE_STATE(s4_entry, s4_run, s4_exit, NULL, NULL),
};
// -------------------------------------------------------------------------


static led_state_object_t led_state_object;

void state_machine_init() {
    smf_set_initial(SMF_CTX(&led_state_object), &led_states[S0_STATE]);
}

int state_machine_run() {
    return smf_run_state(SMF_CTX(&led_state_object));
}   

// S0
static void s0_entry(void* o) {
    printk("Entering State 0\n");
    LED_set(LED0, LED_OFF);
    LED_set(LED1, LED_OFF);
    LED_set(LED2, LED_OFF);
    LED_set(LED3, LED_OFF);
}

static enum smf_state_result s0_run(void* o) {
    if (BTN_check_clear_pressed(BTN0)) 
        smf_set_state(SMF_CTX(&led_state_object), &led_states[S1_STATE]);
    
    return SMF_EVENT_HANDLED;
}

static void s0_exit(void* o){
    printk("Exiting State 0\n");
}

// S1
static void s1_entry(void* o) {
    printk("Entering State 1\n");
    LED_set(LED0, LED_ON);
}

static enum smf_state_result s1_run(void* o) {
    static uint16_t s1_counter = 0;

    if (s1_counter >= 250) {
        LED_toggle(LED0);
        s1_counter = 0;
    }

    if (BTN_check_clear_pressed(BTN3)) 
        smf_set_state(SMF_CTX(&led_state_object), &led_states[S0_STATE]);
    
    if (BTN_check_clear_pressed(BTN2)) 
        smf_set_state(SMF_CTX(&led_state_object), &led_states[S4_STATE]);

    if (BTN_check_clear_pressed(BTN1)) 
        smf_set_state(SMF_CTX(&led_state_object), &led_states[S2_STATE]);

    s1_counter++;

    return SMF_EVENT_HANDLED;
}

static void s1_exit(void* o){
    printk("Exiting State 1\n");
}

// S2
static void s2_entry(void* o) {
    printk("Entering State 2\n");
    LED_set(LED0, LED_ON);
    LED_set(LED2, LED_ON);
    LED_set(LED1, LED_OFF);
    LED_set(LED3, LED_OFF);
}

static enum smf_state_result s2_run(void *o) {
    static uint16_t s2_counter = 0;

    if (BTN_check_clear_pressed(BTN3)) 
        smf_set_state(SMF_CTX(&led_state_object), &led_states[S0_STATE]);
    
    if (s2_counter >= 1000) {
        s2_counter = 0;
        smf_set_state(SMF_CTX(&led_state_object), &led_states[S3_STATE]);
    }
    s2_counter++;

    return SMF_EVENT_HANDLED;
}

static void s2_exit(void* o){
    printk("Exiting State 2\n");
}

// S3
static void s3_entry(void* o) {
    printk("Entering State 3\n");
    LED_set(LED0, LED_OFF);
    LED_set(LED2, LED_OFF);
    LED_set(LED1, LED_ON);
    LED_set(LED3, LED_ON);
}

static enum smf_state_result s3_run(void *o) {
    static uint16_t s3_counter = 0;

    if (BTN_check_clear_pressed(BTN3)) 
        smf_set_state(SMF_CTX(&led_state_object), &led_states[S0_STATE]);

    if (s3_counter >= 2000) {
        s3_counter = 0;
        smf_set_state(SMF_CTX(&led_state_object), &led_states[S2_STATE]);
    }
    s3_counter++;
    return SMF_EVENT_HANDLED;
}

static void s3_exit(void* o){
    printk("Exiting State 3\n");
}

// S4
static void s4_entry(void* o) {
    printk("Entering State 4\n");
    LED_set(LED0, LED_ON);
    LED_set(LED2, LED_ON);
    LED_set(LED1, LED_ON);
    LED_set(LED3, LED_ON);
}

static enum smf_state_result s4_run(void *o) {
    static uint16_t s4_counter = 0;

    if (s4_counter >= 63) {
        LED_toggle(LED0);
        LED_toggle(LED1);
        LED_toggle(LED2);
        LED_toggle(LED3);
        s4_counter = 0;
    }
    if (BTN_check_clear_pressed(BTN3)) 
        smf_set_state(SMF_CTX(&led_state_object), &led_states[S0_STATE]);

    s4_counter++;
    return SMF_EVENT_HANDLED;
}

static void s4_exit(void* o){
    printk("Exiting State 4\n");
}

