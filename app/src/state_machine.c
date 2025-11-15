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
    // variables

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


// Mode: ENTER CHAR

static void enter_char_entry(void *o) {}
static enum smf_state_result enter_char_run(void *o) {}


// Mode: BUILD STRING

static void build_string_entry(void *o){}
static enum smf_state_result build_string_run(void *o){}


// Mode: FINALIZE STRING

static void finalize_entry(void *o){}
static enum smf_state_result finalize_run(void *o){}


// MODE: STANDBY 

static void standby_entry(void *o){}
static enum smf_state_result standby_run(void *o){}