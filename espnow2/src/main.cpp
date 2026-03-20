#include <WiFi.h>
#include <esp_now.h>

typedef struct struct_message {
    char message[32];
    int value;
} struct_message;

struct_message receivedData;

void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
    memcpy(&receivedData, incomingData, sizeof(receivedData));
    Serial.print("From MAC: ");
    for(int i=0; i<6; i++){
        Serial.printf("%02X", mac[i]);
        if(i<5) Serial.print(":");
    }
    Serial.println();
    Serial.print("Message: "); Serial.println(receivedData.message);
    Serial.print("Value: "); Serial.println(receivedData.value);
}

void setup() {
    Serial.begin(115200);
    WiFi.mode(WIFI_STA);

    if (esp_now_init() != ESP_OK) {
        Serial.println("Error initializing ESP-NOW");
        return;
    }

    esp_now_register_recv_cb(OnDataRecv);
}

void loop() {
    // Chỉ chờ dữ liệu
}