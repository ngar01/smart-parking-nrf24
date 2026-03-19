#pragma once

#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/queue.h>
#include <freertos/semphr.h>
#include "wsn_manager.h"
#include "config.h"

// ─── Handles globaux (accessibles depuis main.cpp) ──────
extern QueueHandle_t  xSlotQueue;     // WSN → Barrier task
extern SemaphoreHandle_t xBarrierMutex; // Protection barrière

// ─── Struct passée dans la queue ────────────────────────
struct SlotEvent {
    uint8_t slot_id;
    bool    occupied;
};

// ─── Déclarations des tâches ────────────────────────────
void task_wsn_receive(void* pvParameters);
void task_barrier_control(void* pvParameters);
void task_display_update(void* pvParameters);
void task_watchdog(void* pvParameters);

// ─── Init : crée les queues, mutex et lance les tâches ──
void freertos_init(WSNManager* wsn);