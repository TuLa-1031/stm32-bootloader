// packet structure send to USB/UART
#ifdef  HEADER_H
#define HEADER_H

#pragma pack(1)
typedef struct {
    uint8_t key_word;
    uint8_t command;
    uint16_t payload_len;
    uint32_t seq_num;
    uint8_t payload[1024];
    uint32_t crc32;
}   BootLoaderPacket;
#pragm pack()


#define key_word 0xAB
#endif