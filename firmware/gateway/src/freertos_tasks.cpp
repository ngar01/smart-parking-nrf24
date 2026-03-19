#include "freertos_tasks.h"

// ─── Handles globaux ────────────────────────────────────
QueueHandle_t    xSlotQueue     = nullptr;
SemaphoreHandle_t xBarrierMutex = nullptr;

// ─── Pointeur partagé vers le WSNManager ────────────────
static WSNManager* _wsn = nullptr;

// ────────────────────────────────────────────────────────
// TÂCHE 1 : WSN Receive (priorité HIGH)
// Réceptionne les messages NRF24L01 et envoie dans la queue
// ────────────────────────────────────────────────────────
void task_wsn_receive(void* pvParameters) {
    WSN_Message msg;

    for (;;) {
        if (_wsn->receive(msg)) {
            SlotEvent event = { msg.slot_id, msg.occupied };

            // Envoie l'événement sans bloquer (0 = no wait)
            if (xQueueSend(xSlotQueue, &event, 0) != pdTRUE) {
                DEBUG_SERIAL.println("[RTOS] WARNING: slot queue full!");
            }
        }
        vTaskDelay(pdMS_TO_TICKS(10)); // 10ms polling
    }
}

// ────────────────────────────────────────────────────────
// TÂCHE 2 : Barrier Control (priorité REALTIME)
// Lit la queue et actionne la barrière avec mutex
// ────────────────────────────────────────────────────────
void task_barrier_control(void* pvParameters) {
    SlotEvent event;

    for (;;) {
        // Bloque jusqu'à recevoir un événement
        if (xQueueReceive(xSlotQueue, &event, portMAX_DELAY) == pdTRUE) {

            // Prendre le mutex avant d'agir sur la barrière
            if (xSemaphoreTake(xBarrierMutex, pdMS_TO_TICKS(100)) == pdTRUE) {

                if (!event.occupied) {
                    DEBUG_SERIAL.printf("[BARRIER] Slot %d free → Opening\n", event.slot_id);
                    // TODO Bloc 6 : appel BarrierController::open()
                } else {
                    DEBUG_SERIAL.printf("[BARRIER] Slot %d occupied → Closing\n", event.slot_id);
                    // TODO Bloc 6 : appel BarrierController::close()
                }

                xSemaphoreGive(xBarrierMutex);
            } else {
                DEBUG_SERIAL.println("[BARRIER] WARNING: mutex timeout!");
            }
        }
    }
}

// ────────────────────────────────────────────────────────
// TÂCHE 3 : Display Update (priorité LOW)
// Affiche le statut de toutes les places toutes les 5s
// ────────────────────────────────────────────────────────
void task_display_update(void* pvParameters) {
    for (;;) {
        _wsn->printStatus();
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}

// ────────────────────────────────────────────────────────
// TÂCHE 4 : Watchdog (priorité LOW)
// Vérifie que les nœuds envoient des données régulièrement
// ────────────────────────────────────────────────────────
void task_watchdog(void* pvParameters) {
    const uint32_t TIMEOUT_MS = 30000; // 30s sans signal = alerte

    for (;;) {
        uint32_t now = millis();

        for (uint8_t i = 0; i < MAX_SLOTS; i++) {
            const SlotStatus& slot = _wsn->getSlot(i);

            if (slot.active && (now - slot.last_update_ms) > TIMEOUT_MS) {
                DEBUG_SERIAL.printf("[WATCHDOG] Slot %d — NO SIGNAL for 30s!\n", i);
            }
        }

        vTaskDelay(pdMS_TO_TICKS(10000)); // Vérifie toutes les 10s
    }
}

// ────────────────────────────────────────────────────────
// INIT : crée les primitives et lance les 4 tâches
// ────────────────────────────────────────────────────────
void freertos_init(WSNManager* wsn) {
    _wsn = wsn;

    // Créer la queue et le mutex
    xSlotQueue    = xQueueCreate(QUEUE_SIZE, sizeof(SlotEvent));
    xBarrierMutex = xSemaphoreCreateMutex();

    // Lancer les tâches
    xTaskCreatePinnedToCore(task_wsn_receive,    "WSN_RX",    4096, nullptr, TASK_WSN_PRIORITY,     nullptr, 1);
    xTaskCreatePinnedToCore(task_barrier_control,"BARRIER",   4096, nullptr, TASK_BARRIER_PRIORITY, nullptr, 1);
    xTaskCreatePinnedToCore(task_display_update, "DISPLAY",   2048, nullptr, TASK_DISPLAY_PRIORITY, nullptr, 0);
    xTaskCreatePinnedToCore(task_watchdog,       "WATCHDOG",  2048, nullptr, 1,                     nullptr, 0);

    DEBUG_SERIAL.println("[RTOS] All tasks launched");
}