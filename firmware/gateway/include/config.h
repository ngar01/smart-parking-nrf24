#pragma once

// ─── NRF24L01 ───────────────────────────────────────────
#define NRF_CE_PIN        5
#define NRF_CSN_PIN       17
#define NRF_CHANNEL       76       // Canal RF (0-125)
#define NRF_DATA_RATE     RF24_250KBPS
#define NRF_PA_LEVEL      RF24_PA_HIGH
#define MAX_SLOTS         6        // Nombre max de places de parking

// ─── BARRIER ────────────────────────────────────────────
#define BARRIER_SERVO_PIN 18
#define BARRIER_OPEN_DEG  90
#define BARRIER_CLOSE_DEG 0
#define BARRIER_HOLD_MS   5000    // Temps d'ouverture en ms

// ─── FREERTOS ───────────────────────────────────────────
#define TASK_WSN_PRIORITY       3
#define TASK_BARRIER_PRIORITY   4
#define TASK_DISPLAY_PRIORITY   1
#define QUEUE_SIZE              10

// ─── DEBUG ──────────────────────────────────────────────
#define DEBUG_SERIAL        Serial
#define BAUD_RATE           115200