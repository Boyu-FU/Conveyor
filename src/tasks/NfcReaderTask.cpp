#include "tasks.h"

#include <stdio.h>
#include <string.h>

#include "nfc_parse.h"
#include "nfc_uid.h"

namespace conveyor_bootstrap {

void NfcReaderTask(void* /*parameter*/) {
    bool tag_was_present = false;
    const TickType_t poll_ticks =
        pdMS_TO_TICKS(conveyor_config::kNfcPollPeriodMs);

    for (;;) {
        uint8_t uid[7] = {0};
        uint8_t uid_length = 0;
        const bool tag_present =
            ReadNfcUid(uid, &uid_length, conveyor_config::kNfcPollPeriodMs);

        if (tag_present) {
            if (!tag_was_present) {
                char uid_hex[32];
                char line[128];
                FormatUidHex(uid, uid_length, uid_hex, sizeof(uid_hex));
                snprintf(line, sizeof(line), "TAG_UID: %s", uid_hex);
                Log_Enqueue(line);
            }
            tag_was_present = true;

            char text[128];
            const bool has_text = ReadNfcTagText(text, sizeof(text));
            char ref[conveyor_config::kProductRefCapacity] = {0};
            const ParseStatus status = ParseProductRef(
                reinterpret_cast<const uint8_t*>(text),
                has_text ? strlen(text) : 0, ref, sizeof(ref));

            if (status == PARSE_OK) {
                NfcResultEvent event;
                snprintf(event.ref, sizeof(event.ref), "%s", ref);
                xQueueSend(xQueueNfcResult, &event, 0);
            } else {
                char line[128];
                snprintf(line, sizeof(line), "PARSE_ERROR: %s",
                         ToString(status));
                Log_Enqueue(line);
            }
        } else {
            // 状态变化才打印 NO_TAG，避免串口被刷屏。
            if (tag_was_present) {
                Log_Enqueue("NO_TAG");
            }
            tag_was_present = false;
        }
        vTaskDelay(poll_ticks);
    }
}

}  // namespace conveyor_bootstrap
