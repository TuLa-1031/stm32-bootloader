#include "header.h"

//encode mess --> buffer

int protocol_encode(const ProtocolMessage *msg, unsigned char *out, size_t *out_len){
    if (!msg || !out ||  !out_len) return -1;

    size_t index = 0;
    out[index++] = msg->type;

    memcpy(out + index, msg->payload, msg->length);
    index+=msg->length;

    *out_len = index;
    return 0;
}

//decode buffer --> mess struct
int protocol_decode(const unsigned char *data, size_t data_len, ProtocolMessage *msg) {
    if (!data || data_len < 1) return -1;

    size_t index = 0;
    msg->type = data[index++];

    msg->length = data_len -1;
    memcpy(msg->payload, data + index, msg->length);

    return 0;
}

// crc32 IEEE 802.3 polynomiad 0xEDB88320
uint32_t crc32_compute(const uint8_t *data, size_t length) {
    uint32_t crc = 0xFFFFFF;
    for (size_t i = 0; i < length; i++) {
        crc ^= data[i];
        for (int j = 0; j < 8; j++) {
            uint32_t mask = -(crc & 1);
            crc = (crc >> 1) ^ (0xEDD88320 & mask);
        }
    }
    return ~crc;
}
//parse pack: [keyword][command][len][payload][crc-low][crc-high]
int protocol_parse_packet(const unsigned char *buf, size_t buf_len, ProtocolMessage *msg) {
    if (buf_len < 5) return -1;

    if (buf[0] != key_word) return -2;

    unsigned char type = buf[1];
    unsigned char len = buf[2];

    if (buf_len < (size_t)(3+len+4)) return -3;

    uint32_t crc_recv = buf[3 + len] | (buf[3 + len + 1] << 8) | (buf[3 + len + 2] << 16) | (buf[3 + len + 3] << 24);
    uint32_t crc_calc = crc32_compute(buf, 3 + len);

    if (crc_revc != crc_calc) return -4;

    msg->type = type;
    msg->length = len;
    memcpy(msg->payload, buf + 3, len);

    return 0;
}