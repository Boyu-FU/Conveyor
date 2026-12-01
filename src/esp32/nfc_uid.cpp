#include "nfc_uid.h"

#include <Adafruit_PN532.h>
#include <Arduino.h>

#include <stdio.h>
#include <string.h>

namespace conveyor_bootstrap {
namespace {

constexpr int kPn532IrqPin = 4;
constexpr int kPn532ResetPin = 5;
constexpr int kPn532CsPin = 15;

Adafruit_PN532 nfc(kPn532IrqPin, kPn532ResetPin, kPn532CsPin);
bool nfc_initialized = false;

bool EnsureNfcInitialized() {
    if (nfc_initialized) {
        return true;
    }
    nfc.begin();
    nfc_initialized = nfc.SAMConfig();
    return nfc_initialized;
}

}  // namespace

bool ReadNfcUid(uint8_t* uid, uint8_t* uid_length, uint32_t timeout_ms) {
    if (uid == nullptr || uid_length == nullptr || !EnsureNfcInitialized()) {
        return false;
    }
    return nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, uid_length,
                                   static_cast<uint16_t>(timeout_ms));
}

void FormatUidHex(const uint8_t* uid,
                  uint8_t uid_length,
                  char* out,
                  size_t out_capacity) {
    if (out == nullptr || out_capacity == 0) {
        return;
    }
    size_t cursor = 0;
    out[0] = '\0';
    for (uint8_t i = 0; i < uid_length && cursor + 4 < out_capacity; ++i) {
        if (i > 0) {
            out[cursor++] = ':';
        }
        snprintf(out + cursor, out_capacity - cursor, "%02X", uid[i]);
        cursor += 2;
    }
    out[cursor < out_capacity ? cursor : out_capacity - 1] = '\0';
}

bool ReadNfcTagText(char* out, size_t out_capacity) {
    if (out == nullptr || out_capacity == 0) {
        return false;
    }
#ifdef BOOTSTRAP_FAKE_NDEF_TEXT
    // 无硬件测试时可注入假 NDEF 文本，例如：REF: P042
    snprintf(out, out_capacity, "%s", BOOTSTRAP_FAKE_NDEF_TEXT);
    return true;
#else
    // 真实 NDEF 记录解析依赖具体标签格式，现场接入时在此适配。
    out[0] = '\0';
    return false;
#endif
}

}  // namespace conveyor_bootstrap
