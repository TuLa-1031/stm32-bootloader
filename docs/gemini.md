### 1. Phần cứng: Chọn cái nào "Hardcore" hơn?

STM32F103 (Blue Pill) là quá dễ và tài nguyên ít. Để xứng tầm project lớn, hãy chọn dòng **High-Performance** hoặc **Dual-Core**.

**Gợi ý:** **STM32H747I-DISCO** (hoặc dòng chip **STM32H7** bất kỳ).
* **Tại sao khó?**
    * **Dual Core:** Nó có 1 lõi Cortex-M7 (480MHz) và 1 lõi Cortex-M4 (240MHz). Bootloader phải xử lý việc boot lõi nào trước, đồng bộ hóa giữa 2 lõi.
    * **Memory Management:** Cấu trúc bộ nhớ (Flash/RAM) của dòng H7 rất phức tạp (AXI SRAM, SRAM1, SRAM2, DTCM, ITCM). Việc mapping memory cho bootloader cực kỳ "đau đầu" nhưng thú vị.
    * **Cache:** Phải xử lý D-Cache và I-Cache, nếu không khi ghi vào Flash xong CPU vẫn đọc dữ liệu cũ từ Cache $\rightarrow$ lỗi ngay lập tức.



---

### 2. Phân chia công việc chi tiết (CS vs. CE)

Mục tiêu: Viết một **Secure Bootloader** nạp firmware qua **USB High Speed** (hoặc Ethernet) có mã hóa và xác thực.

#### A. Người Computer Engineering (CE): "Ông chủ của Phần cứng & Low-level"

Nhiệm vụ của CE là đảm bảo phần cứng sẵn sàng, driver hoạt động ổn định và quản lý bộ nhớ vật lý.

**Các đầu việc cụ thể:**
1.  **System Bring-up & Clock Tree:** Cấu hình xung nhịp tối đa cho STM32H7 (480MHz). Thiết lập MPU (Memory Protection Unit) để bảo vệ vùng nhớ Bootloader không bị App ghi đè.
2.  **Flash Driver (Internal & External):**
    * Viết driver để Erase/Write/Read bộ nhớ Flash nội (Internal Flash).
    * *Nâng cao:* Viết driver cho External Flash (QSPI/OSPI) để chứa bản backup firmware (Dual-bank update).
3.  **Communication Driver (Low-level):**
    * Thay vì UART chậm chạp, hãy làm **USB MSC (Mass Storage Class)** hoặc **USB CDC** (giả lập cổng COM nhưng tốc độ cao).
    * Hoặc khó hơn: **Ethernet (LwIP Stack)** để nạp qua mạng LAN.
4.  **Linker Script Magic (Rất quan trọng):**
    * Phân chia vùng nhớ: Sector nào cho Bootloader (ví dụ: $0x08000000$), Sector nào cho App 1, Sector nào cho Config Data.
    * Viết file `.ld` để định nghĩa lại Vector Table.
5.  **Jump Logic:**
    * Viết hàm Assembly/C để set lại **MSP** (Main Stack Pointer), Relocate **Vector Table** (SCB->VTOR), và nhảy (`jump`) sang địa chỉ Reset Handler của Application.

**Tài liệu cần học cho CE:**
* **Datasheet & Reference Manual của STM32H7:** Đọc kỹ chương *Flash Controller* và *Memory Organization*.
* **ARM Cortex-M7 Generic User Guide:** Hiểu về thanh ghi, Stack Pointer, Vector Table.
* **Linker Script Syntax:** Học cách viết file `.ld` (GNU Linker).

#### B. Người Computer Science (CS): "Ông chủ của Protocol, Security & Tooling"

Nhiệm vụ của CS là đảm bảo dữ liệu nạp vào là đúng, bảo mật và xây dựng công cụ để nạp từ máy tính.

**Các đầu việc cụ thể:**
1.  **Communication Protocol Design:**
    * Thiết kế cấu trúc gói tin (Packet Structure): `[Header | Length | Command | Data | CRC | Footer]`.
    * Cơ chế Flow Control: ACK/NACK (gửi 1 gói, chờ xác nhận mới gửi gói tiếp theo).
2.  **Cryptography & Security (Secure Boot):**
    * **Integrity:** Tính toán CRC32 hoặc SHA-256 của toàn bộ firmware để đảm bảo không bị lỗi bit khi truyền.
    * **Confidentiality (Chống sao chép):** Firmware file (`.bin`) trên máy tính sẽ được mã hóa (AES-256). Bootloader phải có key để giải mã trước khi ghi vào Flash.
    * **Authenticity (Chống firmware giả):** Dùng Digital Signature (ECDSA hoặc RSA). CS sẽ tạo một Private Key để ký firmware. Bootloader giữ Public Key để verify chữ ký. Nếu chữ ký sai $\rightarrow$ Từ chối boot.
3.  **Compression (Nén dữ liệu):**
    * Tích hợp thuật toán nén (như LZ4 hoặc miniz) vào Bootloader. Truyền file nén xuống để tiết kiệm thời gian, Bootloader giải nén rồi mới ghi vào Flash.
4.  **Host-side Application (PC Tool):**
    * Viết một tool trên máy tính (Python/C++/Rust) để đọc file `.bin`, mã hóa, ký, và gửi xuống mạch qua cổng USB/Ethernet.
    * Thiết kế giao diện CLI hoặc GUI hiển thị thanh tiến trình (Progress bar).

**Tài liệu cần học cho CS:**
* **Cryptography:** Tìm hiểu AES (CTR/CBC mode), SHA-256, Elliptic Curve Cryptography (ECC). Thư viện gợi ý: *mbedTLS* hoặc *TinyCrypt*.
* **Data Compression:** Tìm hiểu thuật toán LZ77, Huffman coding.
* **Protocol Design:** Tìm hiểu mô hình OSI, cách đóng gói dữ liệu.

---

### 3. Quy trình phối hợp (Workflow)

Để thấy rõ độ sâu, đây là luồng chạy mà 2 bạn phải cùng nhau xây dựng:

1.  **PC (CS làm tool):** Lấy file `app.bin` $\rightarrow$ Nén (LZ4) $\rightarrow$ Mã hóa (AES) $\rightarrow$ Ký (ECDSA) $\rightarrow$ Gửi qua USB.
2.  **STM32 - Tầng Driver (CE làm):** USB nhận gói tin $\rightarrow$ Lưu tạm vào RAM.
3.  **STM32 - Tầng Logic (CS làm):** Giải mã gói tin $\rightarrow$ Verify Checksum $\rightarrow$ Giải nén.
4.  **STM32 - Tầng Hardware (CE làm):** Xóa Flash (Erase) $\rightarrow$ Ghi dữ liệu đã giải nén vào Flash (Write).
5.  **STM32 - Booting (CE + CS):** Verify chữ ký lần cuối (Secure Boot check). Nếu OK $\rightarrow$ Jump to App.

---

### 4. Các tính năng mở rộng để Project "To lớn" hơn

Nếu làm xong những thứ trên mà vẫn thấy chưa đủ, hãy thêm các tính năng này:

1.  **Dual Bank Update (A/B Partitioning):**
    * Chia bộ nhớ làm 2 vùng: Active và Passive.
    * App đang chạy ở vùng A, Bootloader nạp firmware mới vào vùng B.
    * Nếu nạp thành công $\rightarrow$ Lần sau boot từ B. Nếu lỗi $\rightarrow$ Vẫn còn A để chạy (Không bao giờ bị "brick" thiết bị).
    * *Độ khó:* Xử lý Linker Script và Memory Mapping cực khó.

2.  **Delta Update (Diff Patching) - CS challenge:**
    * Chỉ gửi phần **khác nhau** giữa phiên bản cũ và mới (giống cách iOS update).
    * CS phải viết thuật toán tạo file "patch" trên máy tính và thuật toán "patching" trên vi điều khiển.

3.  **Bootloader Recovery Mode:**
    * Sử dụng nút bấm vật lý để ép vào chế độ Bootloader nếu App bị treo.

---

### 5. Tài liệu và Từ khóa (Keywords) để search

* **Sách:**
    * *"Mastering STM32"* (Carmine Noviello) - Chương về Bootloader.
    * *"Embedded Systems Security: Practical Methods for Safe and Secure Software and Systems"* - Để hiểu về Secure Boot.
* **Keywords:**
    * "STM32 In-Application Programming (IAP) UART/USB".
    * "Bare metal Bootloader design patterns".
    * "Linker script `KEEP` keyword", "Vector Table Relocation".
    * "AES-256 bootloader integration".
* **Application Note (Bắt buộc đọc):**
    * AN4657: *STM32 in-application programming (IAP) using the USART*.
    * AN2606: *STM32 microcontroller system memory boot mode*.
    * AN5056: *Integration of Secure Boot and Secure Firmware Update (SBSFU)* (Đây là tài liệu đỉnh cao nhất của ST về security).

Đây là bộ khung sườn (Skeleton) chuẩn công nghiệp cho một dự án **Secure Bootloader**. Cấu trúc này giúp 2 bạn (CS và CE) có thể làm việc song song trên cùng một Repo Git mà ít bị xung đột (conflict) code nhất.

-----

### 1\. Cấu trúc thư mục dự án (Project Structure)

Các bạn nên tạo một Git Repository chung và tổ chức theo cây thư mục này. Mình đã đánh dấu rõ phần nào của ai.

```text
MySecureBootloader/
├── docs/                       # Tài liệu thiết kế chung (Memory Map, Packet Structure)
│
├── firmware/                   # Code chạy trên STM32
│   ├── bootloader/             # Project Bootloader (Chạy trước tiên)
│   │   ├── src/
│   │   │   ├── main.c          # Logic chính: Kiểm tra nút bấm -> Vào Mode nạp hay Jump to App
│   │   │   ├── boot_logic.c    # [CE] Hàm Jump to App, Relocate Vector Table
│   │   │   ├── flash_driver.c  # [CE] Hàm Erase/Write Flash (Internal/External)
│   │   │   └── usb_msc.c       # [CE] Cấu hình USB High Speed
│   │   │
│   │   ├── lib/
│   │   │   ├── crypto/         # [CS] Thư viện mã hóa (AES, SHA, ECC)
│   │   │   ├── compression/    # [CS] Thư viện giải nén (LZ4/MiniZ)
│   │   │   └── protocol.c      # [CS] Xử lý gói tin (Parse packet, check CRC)
│   │   │
│   │   └── linker/
│   │       └── stm32h7_boot.ld # [CE] File quy định vùng nhớ cho Bootloader
│   │
│   └── application/            # Project Test (Blinky LED) để nạp thử
│       ├── src/
│       │   └── main.c
│       └── linker/
│           └── stm32h7_app.ld  # [CE] File quy định vùng nhớ cho App (Offset đi X địa chỉ)
│
└── host_tool/                  # [CS] Tool trên máy tính (Python/C++/Rust)
    ├── packer.py               # Script đóng gói firmware: Bin -> Compress -> Encrypt -> Sign
    ├── flasher.py              # Script gửi file qua USB/UART xuống mạch
    └── keys/                   # Chứa Private Key (Giữ bí mật!)
```

-----

### 2\. Bản đồ bộ nhớ (Memory Map) - Rất quan trọng

Trước khi viết code, CE và CS phải thống nhất bản đồ này. Ví dụ với STM32H7 (Flash bắt đầu từ `0x08000000`).

**Lưu ý:** STM32H7 có các Sector Flash rất lớn (ví dụ 128KB). Bootloader phải nằm gọn trong Sector đầu tiên để tránh khi Erase App lại xóa nhầm Bootloader.

```text
[0x0800 0000] --------------------------- START FLASH
|                                       |
|  SECTOR 0 (128KB) - BOOTLOADER        | -> Chứa code Bootloader, Key Public, Crypto Lib
|                                       |
[0x0802 0000] ---------------------------
|                                       |
|  SECTOR 1 - CONFIG DATA (Optional)    | -> Chứa cờ (Flag): "Có bản update mới cần nạp không?"
|                                       |
[0x0804 0000] --------------------------- START APPLICATION
|                                       |
|  SECTOR 2...N - MAIN APPLICATION      | -> Chứa Firmware chính của người dùng
|  (User Code)                          |
|                                       |
[END FLASH] -----------------------------
```

-----

### 3\. Khung sườn Linker Script (`.ld`)

Đây là phần khó nhất của Bootloader. Bạn **CE** chịu trách nhiệm chính phần này.

#### A. Linker cho Bootloader (`stm32h7_boot.ld`)

Bootloader nằm ở địa chỉ gốc, không có gì thay đổi nhiều so với mặc định.

```ld
/* Entry Point */
ENTRY(Reset_Handler)

/* Memory Definition */
MEMORY
{
  /* Dành 128KB đầu tiên cho Bootloader */
  FLASH (rx)      : ORIGIN = 0x08000000, LENGTH = 128K
  
  /* RAM (DTCM/AXI SRAM) - Cấu hình tùy chip H7 */
  RAM (xrw)       : ORIGIN = 0x20000000, LENGTH = 128K
}

SECTIONS
{
    /* Code nằm ở đầu Flash */
    .text :
    {
        KEEP(*(.isr_vector)) /* Vector Table gốc */
        *(.text*)
        *(.rodata*)
    } > FLASH
    
    /* ... Các phần .data, .bss khai báo như bình thường ... */
}
```

#### B. Linker cho Application (`stm32h7_app.ld`)

Đây là file dùng để compile cái App Blinky LED. Nó **bắt buộc** phải né vùng nhớ của Bootloader ra.

```ld
/* Entry Point */
ENTRY(Reset_Handler)

/* Memory Definition */
MEMORY
{
  /* BẮT ĐẦU TỪ 0x08040000 (Né 256KB đầu: 128K Boot + 128K Config) */
  /* Lưu ý: Check Datasheet xem Sector 2 bắt đầu từ đâu. Giả sử là offset 256KB */
  FLASH_APP (rx)  : ORIGIN = 0x08040000, LENGTH = 768K 
  
  RAM (xrw)       : ORIGIN = 0x20000000, LENGTH = 128K
}

SECTIONS
{
    /* Vector Table của App sẽ nằm ở 0x08040000 */
    .isr_vector :
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector)) 
        . = ALIGN(4);
    } > FLASH_APP

    .text :
    {
        *(.text*)
        *(.rodata*)
    } > FLASH_APP
}
```

-----

### 4\. Code mẫu: Logic nhảy (Jump) của CE

Trong `firmware/bootloader/src/boot_logic.c`, bạn **CE** cần viết hàm này để trao quyền điều khiển cho App.

```c
#define APP_START_ADDRESS  0x08040000

typedef void (*pFunction)(void);

void JumpToApplication(void) {
    uint32_t JumpAddress;
    pFunction Jump_To_Application;

    // 1. Kiểm tra xem địa chỉ Stack Pointer của App có hợp lệ không (Optional)
    if (((*(__IO uint32_t*)APP_START_ADDRESS) & 0x2FFE0000 ) == 0x20000000) {
        
        // 2. Tắt hết ngắt (Rất quan trọng! Nếu ngắt xảy ra khi đang nhảy -> Crash)
        __disable_irq();
        
        // 3. Lấy địa chỉ Reset Handler từ Vector Table của App (Vị trí thứ 2)
        JumpAddress = *(__IO uint32_t*) (APP_START_ADDRESS + 4);
        Jump_To_Application = (pFunction) JumpAddress;

        // 4. Set lại Main Stack Pointer (MSP)
        __set_MSP(*(__IO uint32_t*) APP_START_ADDRESS);

        // 5. Dời Vector Table về địa chỉ App (Với dòng Cortex-M0 thì khó, M4/M7 thì dễ)
        SCB->VTOR = APP_START_ADDRESS;

        // 6. Nhảy!
        Jump_To_Application();
    }
}
```

-----

### 5\. Code mẫu: Cấu trúc gói tin của CS

Trong `firmware/bootloader/lib/protocol.c` và tool Python, bạn **CS** cần thống nhất struct này.

```c
// Packet Structure gửi qua USB/UART
#pragma pack(1) // Đảm bảo không bị padding byte thừa
typedef struct {
    uint8_t  magic_word;      // Ví dụ: 0x5A (để nhận diện bắt đầu gói)
    uint8_t  command;         // 0x01: Start, 0x02: Data, 0x03: End
    uint16_t data_len;        // Độ dài payload
    uint32_t sequence_num;    // Số thứ tự gói tin (chống mất gói)
    uint8_t  payload[1024];   // Dữ liệu firmware (Đã mã hóa)
    uint32_t crc32;           // Checksum của toàn bộ gói
} BootloaderPacket;
#pragma pack()
```

### Lời khuyên cuối cùng cho giai đoạn khởi động:

1.  **Bước 1 (Hello World):**
      * **CE:** Viết 2 project đơn giản (Bootloader chỉ in dòng "Hello Boot", App chỉ nháy LED).
      * **Mục tiêu:** Nạp Bootloader, Bootloader chạy xong tự nhảy sang App nháy LED được. (Chưa cần tính năng nạp đè). Thành công bước này là xong 50% độ khó phần cứng.
2.  **Bước 2 (Giao tiếp):**
      * **CS:** Viết Python script gửi 1 chuỗi byte xuống.
      * **CE:** Bootloader nhận chuỗi đó, lưu vào RAM, in ngược lại ra màn hình.
3.  **Bước 3 (Ghi Flash):**
      * Kết hợp lại: Gửi -\> Nhận -\> Ghi vào Flash -\> Nhảy.
