#pragma once

#include <cstdint>
#include <vector>

struct MFRC522_T;

namespace pico_shell::hal {

/**
 * @brief Hardware abstraction for an RFID/NFC tag reader.
 */
class IRfidReader {
public:
    virtual ~IRfidReader() = default;

    /**
     * @brief Poll for a tag and read its UID if present.
     * @param uid_out Populated with the tag's UID bytes on success.
     * @return true if a tag was detected and read, false otherwise.
     */
    virtual bool read_uid(std::vector<uint8_t>& uid_out) = 0;
};

/**
 * @brief MFRC522 SPI RFID reader driver wrapper.
 */
class Mfrc522Reader final : public IRfidReader {
public:
    Mfrc522Reader();

    bool read_uid(std::vector<uint8_t>& uid_out) override;

private:
    MFRC522_T* mfrc_ = nullptr;
};

} // namespace pico_shell::hal
