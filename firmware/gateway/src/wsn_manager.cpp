#include "wsn_manager.h"

WSNManager::WSNManager(uint8_t ce_pin, uint8_t csn_pin)
    : _radio(ce_pin, csn_pin)
{
    // Init des slots
    for (uint8_t i = 0; i < MAX_SLOTS; i++) {
        _slots[i] = { i, false, 0, 0, false };
    }
}

bool WSNManager::begin() {
    if (!_radio.begin()) {
        DEBUG_SERIAL.println("[WSN] ERROR: NRF24L01 not detected!");
        return false;
    }

    _radio.setChannel(NRF_CHANNEL);
    _radio.setDataRate(NRF_DATA_RATE);
    _radio.setPALevel(NRF_PA_LEVEL);
    _radio.setPayloadSize(sizeof(WSN_Message));
    _radio.setCRCLength(RF24_CRC_16);

    // Ouvrir un pipe d'écoute par slot
    for (uint8_t i = 0; i < MAX_SLOTS; i++) {
        _radio.openReadingPipe(i, _addresses[i]);
    }

    _radio.startListening();

    DEBUG_SERIAL.println("[WSN] NRF24L01 initialized — listening on 6 pipes");
    return true;
}

bool WSNManager::receive(WSN_Message& msg) {
    uint8_t pipe;

    if (_radio.available(&pipe)) {
        _radio.read(&msg, sizeof(WSN_Message));
        msg.timestamp_ms = millis();

        DEBUG_SERIAL.printf("[WSN] Slot %d | %s | Bat: %dmV\n",
            msg.slot_id,
            msg.occupied ? "OCCUPIED" : "FREE",
            msg.battery_mv
        );

        _updateSlot(msg);
        return true;
    }

    return false;  // Rien reçu, non-bloquant
}

void WSNManager::_updateSlot(const WSN_Message& msg) {
    if (msg.slot_id >= MAX_SLOTS) return;

    _slots[msg.slot_id].occupied       = msg.occupied;
    _slots[msg.slot_id].battery_mv     = msg.battery_mv;
    _slots[msg.slot_id].last_update_ms = msg.timestamp_ms;
    _slots[msg.slot_id].active         = true;
}

const SlotStatus& WSNManager::getSlot(uint8_t id) const {
    return _slots[id];
}

void WSNManager::printStatus() const {
    DEBUG_SERIAL.println("─── Parking Status ───────────────");
    for (uint8_t i = 0; i < MAX_SLOTS; i++) {
        if (!_slots[i].active) {
            DEBUG_SERIAL.printf("  Slot %d : [NO SIGNAL]\n", i);
        } else {
            DEBUG_SERIAL.printf("  Slot %d : %s | Bat: %dmV\n",
                i,
                _slots[i].occupied ? "🔴 OCCUPIED" : "🟢 FREE",
                _slots[i].battery_mv
            );
        }
    }
    DEBUG_SERIAL.println("──────────────────────────────────");
}