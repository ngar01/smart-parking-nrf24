#include <Arduino.h>
#include "config.h"
#include "wsn_manager.h"
#include "freertos_tasks.h"

// ─── Instances globales ──────────────────────────────────
WSNManager wsn(NRF_CE_PIN, NRF_CSN_PIN);

void setup() {
    DEBUG_SERIAL.begin(BAUD_RATE);
    delay(500);

    DEBUG_SERIAL.println("====================================");
    DEBUG_SERIAL.println("  Smart Parking Gateway — Boot");
    DEBUG_SERIAL.println("====================================");

    // Init WSN
    if (!wsn.begin()) {
        DEBUG_SERIAL.println("[MAIN] FATAL: WSN init failed. Halting.");
        while (true) { delay(1000); }
    }

    // Lancer FreeRTOS
    freertos_init(&wsn);

    // setup() se termine, FreeRTOS prend le relais
    DEBUG_SERIAL.println("[MAIN] System ready.");
}

void loop() {
    // Vide — tout est géré par les tâches FreeRTOS
    vTaskDelay(portMAX_DELAY);
}