#pragma once

#include <Arduino.h>
#include <RF24.h>
#include "config.h"

// ─── Structure d'un message reçu d'un nœud capteur ──────
struct WSN_Message {
    uint8_t  slot_id;       // ID de la place (0 à MAX_SLOTS-1)
    bool     occupied;      // true = occupée, false = libre
    uint16_t battery_mv;    // Tension batterie en millivolts
    uint32_t timestamp_ms;  // Timestamp local à la réception
};

// ─── État d'une place de parking ────────────────────────
struct SlotStatus {
    uint8_t  id;
    bool     occupied;
    uint16_t battery_mv;
    uint32_t last_update_ms;
    bool     active;        // false = nœud jamais contacté
};

class WSNManager {
public:
    WSNManager(uint8_t ce_pin, uint8_t csn_pin);

    bool    begin();
    bool    receive(WSN_Message& msg);   // Non-bloquant
    void    printStatus() const;

    const SlotStatus& getSlot(uint8_t id) const;

private:
    RF24        _radio;
    SlotStatus  _slots[MAX_SLOTS];

    // Adresses des 6 pipes (1 par nœud)
    const uint8_t _addresses[MAX_SLOTS][6] = {
        "SLOT0", "SLOT1", "SLOT2",
        "SLOT3", "SLOT4", "SLOT5"
    };

    void _updateSlot(const WSN_Message& msg);
};