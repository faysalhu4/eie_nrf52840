/*
 * main.c
 */

/* IMPORTS */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#include "BTN.h"
#include "LED.h"
#include <string.h>


#include <errno.h>
#include <inttypes.h>
#include <stddef.h>
#include <stdlib.h>
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/conn.h>
#include <zephyr/bluetooth/gatt.h>
#include <zephyr/bluetooth/hci.h>
#include <zephyr/bluetooth/uuid.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/byteorder.h>
#include <zephyr/sys/printk.h>
#include <zephyr/types.h>

/* MACROS */
#define SLEEP_MS 1


/* VARIABLES */

static struct bt_uuid_128 BLE_CUSTOM_SERVICE_UUID =
    BT_UUID_INIT_128(BT_UUID_128_ENCODE(0x11111111, 0x2222, 0x3333, 0x4444, 0x000000000001));
static struct bt_uuid_128 BLE_CUSTOM_CHARACTERISTIC_UUID =
    BT_UUID_INIT_128(BT_UUID_128_ENCODE(0x11111111, 0x2222, 0x3333, 0x4444, 0x000000000002));

static struct bt_conn* my_connection;

/* FUNCTIONS */

static void ble_on_device_connected(struct bt_conn* conn, uint8_t err) {

  if (err != 0) {
    if (my_connection != NULL) {
        bt_conn_unref(my_connection);
        my_connection = NULL;
    }
    return;
  }
  if (conn != my_connection) {
    return;
  }
  char addr[BT_ADDR_LE_STR_LEN];
  bt_addr_le_to_str(bt_conn_get_dst(conn), addr, sizeof(addr));
  printk("Connected: %s\n", addr);
}

static void ble_on_device_disconnected(struct bt_conn* conn, uint8_t reason) {
  if (conn != my_connection) {
    return;
  }
  bt_conn_unref(my_connection);
  my_connection = NULL;
  const char* disc = bt_hci_err_to_str(reason); 
  printk("Disconnected: %s\n", disc);
}

BT_CONN_CB_DEFINE(conn_callbacks) = {
    .connected = ble_on_device_connected,
    .disconnected = ble_on_device_disconnected,
};
static bool ble_get_adv_device_name_cb(struct bt_data* data, void* user_data) {
  char* name = user_data;

  if (data->type == BT_DATA_NAME_COMPLETE || data->type == BT_DATA_NAME_SHORTENED) {
    memcpy(name, data->data, data->data_len);
    name[data->data_len] = 0; // Null-terminator
    return false; // Stop parsing
  }

  return true; // Continue looking through this advertising packet
}

static void ble_on_advertisement_received(const bt_addr_le_t* addr, int8_t rssi, uint8_t type, struct net_buf_simple* ad) {
  // filter irrelevant packets first
  if (my_connection != NULL) {
    return; 
  }
  if ((type != BT_GAP_ADV_TYPE_ADV_IND) && (type != BT_GAP_ADV_TYPE_ADV_DIRECT_IND)) {
    return;
  }

  char name[32] = {0};
  bt_data_parse(ad, ble_get_adv_device_name_cb, name);


  char addr_str[BT_ADDR_LE_STR_LEN];
  bt_addr_le_to_str(addr, addr_str, sizeof(addr_str));
  printk("\nPacket Name: %s", name);
  printk("\nMAC Address: %s", addr_str);
  // do the name check, and the stop scan 


  if (rssi < -50) {
    return;
  }

  if (strcmp(name, "FH") == 0) 
  {
    int conn;
    bt_le_scan_stop();

    conn = bt_conn_le_create(addr, BT_CONN_LE_CREATE_CONN, BT_LE_CONN_PARAM_DEFAULT, &my_connection);

    if (conn != 0) {
      printk("Connection Failed...");
      return;
    }
  }
};


/* MAIN */

int main(void) {
  int scan_err;
  int err = bt_enable(NULL);
  if (err) {
    printk("\nBluetooth init failed (err %d)\n", err);
    return 0;
  } else {
    printk("\nBluetooth initialized\n");
  }

  scan_err = bt_le_scan_start(BT_LE_SCAN_PASSIVE, ble_on_advertisement_received);
  if (scan_err != 0) {
    printk("\nBLE Advertising failed");
  }

  if (0 > BTN_init()) {
    return 0;
  }
  if (0 > LED_init()) {
    return 0;
  }

  while(1) {
    k_msleep(SLEEP_MS);
  }
	return 0;
}
