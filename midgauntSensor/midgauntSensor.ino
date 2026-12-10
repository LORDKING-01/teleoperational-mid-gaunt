#include <WiFi.h>
#include <esp_now.h>
#include "Pot.h"

uint8_t receiverMac[] = {0x58, 0x2A, 0xBD, 0xDB, 0xA9, 0x84}; //mac address of the recieving board

//init pots
Pot trapPot(15);
Pot shoulderPot(33);

typedef struct { //box to contain our pot values to send later
  int shoulderPotVal;
  int trapPotVal;
} potPacket;
  potPacket outgoing;

void onSend(const wifi_tx_info_t *info, esp_now_send_status_t status) { //called after it tries to send a packet
  Serial.println(shoulderPot.update());
  if (status == ESP_NOW_SEND_SUCCESS){
    Serial.println("Sent packet.");
  }

  else{
    Serial.println("Failed to send packet.");
  }

}


void setup(){
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_register_send_cb(onSend); // calls onSend after each packet send

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, receiverMac, 6);
  //copy recievermac into peer.peradr

  esp_now_add_peer(&peer); //finish registration of the baord

  //init pots
  trapPot.begin();
  shoulderPot.begin();
}

void loop(){
  

  outgoing.shoulderPotVal = shoulderPot.update();
  outgoing.trapPotVal = trapPot.update();
  esp_now_send(receiverMac, (uint8_t *)&outgoing, sizeof(outgoing));
  delay(200);
}