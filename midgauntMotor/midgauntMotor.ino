#include <WiFi.h>
#include <esp_now.h>

typedef struct { //box to contain our pot values to receive later
  int shoulderPotVal;
  int trapPotVal;
} potPacket;

potPacket incoming;

void onReceive(const esp_now_recv_info_t *info, const uint8_t *data, int len){
  if (len == sizeof(potPacket)) {
    memcpy(&incoming, data, sizeof(potPacket));
    if (incoming.shoulderPotVal > 2000){
      digitalWrite(33, HIGH);
    }
    else{
      digitalWrite(33, LOW);
    }
    Serial.println(incoming.shoulderPotVal);
      }

}


void setup(){
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_register_recv_cb(onReceive); //runs onrecieve whenever data is received

  //init pins
  pinMode(33, OUTPUT);

}

void loop(){

}