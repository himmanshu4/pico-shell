#include "hal/rfid.hpp"

extern "C" {
#include "mfrc522.h"
}

namespace pico_shell::hal {

Mfrc522Reader::Mfrc522Reader() {
    mfrc_ = MFRC522_Init();
    PCD_Init(mfrc_, spi0);
}

bool Mfrc522Reader::read_uid(std::vector<uint8_t>& uid_out) {
    if (!mfrc_) {
        return false;
    }
    if (!PICC_IsNewCardPresent(mfrc_)) {
        return false;
    }
    if (!PICC_ReadCardSerial(mfrc_)) {
        return false;
    }

    uid_out.assign(mfrc_->uid.uidByte, mfrc_->uid.uidByte + mfrc_->uid.size);
    return true;
}

} // namespace pico_shell::hal
