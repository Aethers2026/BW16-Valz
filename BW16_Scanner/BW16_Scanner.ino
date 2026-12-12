#include <Arduino.h>

extern "C" {
#include "wifi_conf.h"
}

static rtw_result_t printNetwork(rtw_scan_handler_result_t *result) {
    if (result->scan_complete) {
        Serial.println("Pemindaian selesai.");
        return RTW_SUCCESS;
    }

    const rtw_scan_result_t &ap = result->ap_details;
    Serial.print(ap.channel);
    Serial.print('\t');
    Serial.print(ap.signal_strength);
    Serial.print('\t');
    if (ap.SSID.len == 0) {
        Serial.print("(SSID tersembunyi)");
    } else {
        for (size_t i = 0; i < ap.SSID.len && i < sizeof(ap.SSID.val); ++i) {
            uint8_t c = ap.SSID.val[i];
            Serial.write(c < 32 || c == 127 ? '?' : c);
        }
    }
    Serial.println();
    return RTW_SUCCESS;
}

void setup() {
    Serial.begin(115200);
    Serial.setTimeout(200);
    Serial.println("BW16 Wi-Fi Scanner | Ketik scan lalu tekan Enter.");
}

void loop() {
    if (!Serial.available()) {
        delay(10);
        return;
    }

    String command = Serial.readStringUntil('\n');
    command.trim();
    if (command == "scan") {
        if (wifi_on(RTW_MODE_STA) < 0) {
            Serial.println("Wi-Fi gagal diaktifkan. Coba scan lagi.");
            return;
        }
        Serial.println("Kanal\tRSSI (dBm)\tSSID");
        if (wifi_scan_networks(printNetwork, nullptr) != RTW_SUCCESS) {
            Serial.println("Pemindaian gagal dimulai. Coba lagi.");
        }
    } else if (command.length() > 0) {
        Serial.println("Perintah tersedia: scan");
    }
}
