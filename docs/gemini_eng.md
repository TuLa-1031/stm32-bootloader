# Secure Bootloader Project: CS & CE Collaboration

This is an **extremely ideal** team division (1 CS - Leaning towards algorithms, security, high-level software; 1 CE - Leaning towards computer architecture, circuits, signals).

For this project to be sufficiently "broad and deep" for 2 people, you cannot just make a simple UART Bootloader (because one person can finish that in 3 days). You need to aim for a **Secure Bootloader with Firmware Update Over-The-Air (FOTA) or High-Speed Bus**.

Below is the detailed plan, work division, and advanced hardware suggestions.

-----

### 1\. Hardware: Choose which one is more "Hardcore"?

STM32F103 (Blue Pill) is too easy and has few resources. To be worthy of a large project, choose a **High-Performance** or **Dual-Core** series.

**Suggestion:** **STM32H747I-DISCO** (or any **STM32H7** chip).

  * **Why is it hard?**
      * **Dual Core:** It has 1 Cortex-M7 core (480MHz) and 1 Cortex-M4 core (240MHz). The Bootloader must handle which core boots first and synchronization between the 2 cores.
      * **Memory Management:** The memory structure (Flash/RAM) of the H7 series is very complex (AXI SRAM, SRAM1, SRAM2, DTCM, ITCM). Mapping memory for the bootloader is extremely "headache-inducing" but interesting.
      * **Cache:** Must handle D-Cache and I-Cache, otherwise, after writing to Flash, the CPU might still read old data from Cache $\rightarrow$ immediate error.

-----

### 2\. Detailed Work Division (CS vs. CE)

Goal: Write a **Secure Bootloader** to flash firmware via **USB High Speed** (or Ethernet) with encryption and authentication.

#### A. Computer Engineering (CE): "The Boss of Hardware & Low-level"

The duty of CE is to ensure the hardware is ready, drivers work stably, and manage physical memory.

**Specific Tasks:**

1.  **System Bring-up & Clock Tree:** Configure maximum clock speed for STM32H7 (480MHz). Set up MPU (Memory Protection Unit) to protect the Bootloader memory region from being overwritten by the App.
2.  **Flash Driver (Internal & External):**
      * Write drivers to Erase/Write/Read Internal Flash memory.
      * *Advanced:* Write drivers for External Flash (QSPI/OSPI) to store firmware backup (Dual-bank update).
3.  **Communication Driver (Low-level):**
      * Instead of slow UART, do **USB MSC (Mass Storage Class)** or **USB CDC** (emulating COM port but high speed).
      * Or harder: **Ethernet (LwIP Stack)** to flash via LAN network.
4.  **Linker Script Magic (Very Important):**
      * Partition memory regions: Which Sector for Bootloader (e.g., $0x08000000$), which Sector for App 1, which Sector for Config Data.
      * Write `.ld` file to redefine the Vector Table.
5.  **Jump Logic:**
      * Write Assembly/C function to reset **MSP** (Main Stack Pointer), Relocate **Vector Table** (SCB-\>VTOR), and jump to the Reset Handler address of the Application.

**Documents needed for CE:**

  * **STM32H7 Datasheet & Reference Manual:** Read the *Flash Controller* and *Memory Organization* chapters carefully.
  * **ARM Cortex-M7 Generic User Guide:** Understand Registers, Stack Pointer, Vector Table.
  * **Linker Script Syntax:** Learn how to write `.ld` files (GNU Linker).

#### B. Computer Science (CS): "The Boss of Protocol, Security & Tooling"

The duty of CS is to ensure the data flashed is correct, secure, and build tools to flash from the computer.

**Specific Tasks:**

1.  **Communication Protocol Design:**
      * Design packet structure: `[Header | Length | Command | Data | CRC | Footer]`.
      * Flow Control mechanism: ACK/NACK (send 1 packet, wait for confirmation before sending the next).
2.  **Cryptography & Security (Secure Boot):**
      * **Integrity:** Calculate CRC32 or SHA-256 of the entire firmware to ensure no bit errors during transmission.
      * **Confidentiality (Anti-cloning):** Firmware file (`.bin`) on the computer will be encrypted (AES-256). Bootloader must have the key to decrypt before writing to Flash.
      * **Authenticity (Anti-fake firmware):** Use Digital Signature (ECDSA or RSA). CS will create a Private Key to sign firmware. Bootloader holds the Public Key to verify the signature. If signature is wrong $\rightarrow$ Deny boot.
3.  **Compression (Data Compression):**
      * Integrate compression algorithms (like LZ4 or miniz) into Bootloader. Transmit compressed file to save time, Bootloader decompresses then writes to Flash.
4.  **Host-side Application (PC Tool):**
      * Write a tool on PC (Python/C++/Rust) to read `.bin` file, encrypt, sign, and send to the board via USB/Ethernet port.
      * Design CLI or GUI interface showing progress bar.

**Documents needed for CS:**

  * **Cryptography:** Learn AES (CTR/CBC mode), SHA-256, Elliptic Curve Cryptography (ECC). Suggested libraries: *mbedTLS* or *TinyCrypt*.
  * **Data Compression:** Learn LZ77 algorithm, Huffman coding.
  * **Protocol Design:** Learn OSI model, how to package data.

-----

### 3\. Collaboration Workflow

To see the depth clearly, here is the flow that both of you must build together:

1.  **PC (CS makes tool):** Take `app.bin` $\rightarrow$ Compress (LZ4) $\rightarrow$ Encrypt (AES) $\rightarrow$ Sign (ECDSA) $\rightarrow$ Send via USB.
2.  **STM32 - Driver Layer (CE makes):** USB receives packet $\rightarrow$ Save temporarily to RAM.
3.  **STM32 - Logic Layer (CS makes):** Decrypt packet $\rightarrow$ Verify Checksum $\rightarrow$ Decompress.
4.  **STM32 - Hardware Layer (CE makes):** Erase Flash $\rightarrow$ Write decompressed data to Flash.
5.  **STM32 - Booting (CE + CS):** Verify signature one last time (Secure Boot check). If OK $\rightarrow$ Jump to App.

-----

### 4\. Extended Features to make the Project "Bigger"

If you finish the above and still feel it's not enough, add these features:

1.  **Dual Bank Update (A/B Partitioning):**

      * Divide memory into 2 zones: Active and Passive.
      * App is running in zone A, Bootloader flashes new firmware into zone B.
      * If flash successful $\rightarrow$ Next time boot from B. If error $\rightarrow$ Still have A to run (Never "brick" the device).
      * *Difficulty:* Handling Linker Script and Memory Mapping is extremely hard.

2.  **Delta Update (Diff Patching) - CS challenge:**

      * Only send the **different** parts between old and new versions (like how iOS updates).
      * CS must write algorithm to create "patch" file on PC and "patching" algorithm on microcontroller.

3.  **Bootloader Recovery Mode:**

      * Use a physical button to force entry into Bootloader mode if App hangs.

-----

### 5\. Documents and Keywords to Search

  * **Books:**
      * *"Mastering STM32"* (Carmine Noviello) - Chapter on Bootloader.
      * *"Embedded Systems Security: Practical Methods for Safe and Secure Software and Systems"* - To understand Secure Boot.
  * **Keywords:**
      * "STM32 In-Application Programming (IAP) UART/USB".
      * "Bare metal Bootloader design patterns".
      * "Linker script `KEEP` keyword", "Vector Table Relocation".
      * "AES-256 bootloader integration".
  * **Application Note (Must Read):**
      * AN4657: *STM32 in-application programming (IAP) using the USART*.
      * AN2606: *STM32 microcontroller system memory boot mode*.
      * AN5056: *Integration of Secure Boot and Secure Firmware Update (SBSFU)* (This is ST's top-tier document on security).

-----

This is the industry-standard **Skeleton** for a **Secure Bootloader** project. This structure helps you two (CS and CE) work in parallel on the same Git Repo with minimal code conflict.

### 1\. Project Structure

You should create a shared Git Repository and organize it according to this directory tree. I have clearly marked which part belongs to whom.

```text
MySecureBootloader/
├── docs/                       # General design docs (Memory Map, Packet Structure)
│
├── firmware/                   # Code running on STM32
│   ├── bootloader/             # Bootloader Project (Runs first)
│   │   ├── src/
│   │   │   ├── main.c          # Main Logic: Check button -> Enter Load Mode or Jump to App
│   │   │   ├── boot_logic.c    # [CE] Jump to App function, Relocate Vector Table
│   │   │   ├── flash_driver.c  # [CE] Erase/Write Flash function (Internal/External)
│   │   │   └── usb_msc.c       # [CE] USB High Speed configuration
│   │   │
│   │   ├── lib/
│   │   │   ├── crypto/         # [CS] Crypto library (AES, SHA, ECC)
│   │   │   ├── compression/    # [CS] Decompression library (LZ4/MiniZ)
│   │   │   └── protocol.c      # [CS] Packet handling (Parse packet, check CRC)
│   │   │
│   │   └── linker/
│   │       └── stm32h7_boot.ld # [CE] File defining memory region for Bootloader
│   │
│   └── application/            # Test Project (Blinky LED) to try flashing
│       ├── src/
│       │   └── main.c
│       └── linker/
│           └── stm32h7_app.ld  # [CE] File defining memory region for App (Offset by X address)
│
└── host_tool/                  # [CS] Tool on PC (Python/C++/Rust)
    ├── packer.py               # Script to pack firmware: Bin -> Compress -> Encrypt -> Sign
    ├── flasher.py              # Script to send file via USB/UART to board
    └── keys/                   # Contains Private Key (Keep secret!)
```

-----

### 2\. Memory Map - Very Important

Before writing code, CE and CS must unify this map. For example with STM32H7 (Flash starts from `0x08000000`).

**Note:** STM32H7 has very large Flash Sectors (e.g., 128KB). The Bootloader must fit entirely within the first Sector to avoid accidentally erasing the Bootloader when Erasing the App.

```text
[0x0800 0000] --------------------------- START FLASH
|                                       |
|  SECTOR 0 (128KB) - BOOTLOADER        | -> Contains Bootloader code, Public Key, Crypto Lib
|                                       |
[0x0802 0000] ---------------------------
|                                       |
|  SECTOR 1 - CONFIG DATA (Optional)    | -> Contains Flag: "Is there a new update needed?"
|                                       |
[0x0804 0000] --------------------------- START APPLICATION
|                                       |
|  SECTOR 2...N - MAIN APPLICATION      | -> Contains main User Firmware
|  (User Code)                          |
|                                       |
[END FLASH] -----------------------------
```

-----

### 3\. Linker Script Skeleton (`.ld`)

This is the hardest part of a Bootloader. **CE** is primarily responsible for this part.

#### A. Linker for Bootloader (`stm32h7_boot.ld`)

Bootloader lies at the base address, not much changes compared to default.

```ld
/* Entry Point */
ENTRY(Reset_Handler)

/* Memory Definition */
MEMORY
{
  /* Reserve first 128KB for Bootloader */
  FLASH (rx)      : ORIGIN = 0x08000000, LENGTH = 128K
  
  /* RAM (DTCM/AXI SRAM) - Configuration depends on H7 chip */
  RAM (xrw)       : ORIGIN = 0x20000000, LENGTH = 128K
}

SECTIONS
{
    /* Code lies at start of Flash */
    .text :
    {
        KEEP(*(.isr_vector)) /* Original Vector Table */
        *(.text*)
        *(.rodata*)
    } > FLASH
    
    /* ... .data, .bss sections declared as normal ... */
}
```

#### B. Linker for Application (`stm32h7_app.ld`)

This is the file used to compile the Blinky LED App. It **must** avoid the Bootloader memory region.

```ld
/* Entry Point */
ENTRY(Reset_Handler)

/* Memory Definition */
MEMORY
{
  /* START FROM 0x08040000 (Avoid first 256KB: 128K Boot + 128K Config) */
  /* Note: Check Datasheet to see where Sector 2 starts. Assume it is offset 256KB */
  FLASH_APP (rx)  : ORIGIN = 0x08040000, LENGTH = 768K 
  
  RAM (xrw)       : ORIGIN = 0x20000000, LENGTH = 128K
}

SECTIONS
{
    /* Vector Table of App will lie at 0x08040000 */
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

### 4\. Sample Code: Jump Logic of CE

In `firmware/bootloader/src/boot_logic.c`, **CE** needs to write this function to hand over control to the App.

```c
#define APP_START_ADDRESS  0x08040000

typedef void (*pFunction)(void);

void JumpToApplication(void) {
    uint32_t JumpAddress;
    pFunction Jump_To_Application;

    // 1. Check if Stack Pointer address of App is valid (Optional)
    if (((*(__IO uint32_t*)APP_START_ADDRESS) & 0x2FFE0000 ) == 0x20000000) {
        
        // 2. Disable all interrupts (Very important! If interrupt happens while jumping -> Crash)
        __disable_irq();
        
        // 3. Get Reset Handler address from App's Vector Table (Position 2)
        JumpAddress = *(__IO uint32_t*) (APP_START_ADDRESS + 4);
        Jump_To_Application = (pFunction) JumpAddress;

        // 4. Set Main Stack Pointer (MSP)
        __set_MSP(*(__IO uint32_t*) APP_START_ADDRESS);

        // 5. Relocate Vector Table to App address (Hard on Cortex-M0, Easy on M4/M7)
        SCB->VTOR = APP_START_ADDRESS;

        // 6. Jump!
        Jump_To_Application();
    }
}
```

-----

### 5\. Sample Code: Packet Structure of CS

In `firmware/bootloader/lib/protocol.c` and Python tool, **CS** needs to unify this struct.

```c
// Packet Structure sent via USB/UART
#pragma pack(1) // Ensure no extra padding bytes
typedef struct {
    uint8_t  magic_word;      // Example: 0x5A (to identify packet start)
    uint8_t  command;         // 0x01: Start, 0x02: Data, 0x03: End
    uint16_t data_len;        // Payload length
    uint32_t sequence_num;    // Packet sequence number (anti-loss)
    uint8_t  payload[1024];   // Firmware data (Encrypted)
    uint32_t crc32;           // Checksum of entire packet
} BootloaderPacket;
#pragma pack()
```

### Final advice for the startup phase:

1.  **Step 1 (Hello World):**
      * **CE:** Write 2 simple projects (Bootloader only prints "Hello Boot", App only blinks LED).
      * **Goal:** Flash Bootloader, Bootloader finishes running and automatically jumps to App to blink LED. (No overwrite feature needed yet). Succeeding in this step means 50% of hardware difficulty is done.
2.  **Step 2 (Communication):**
      * **CS:** Write Python script to send a byte string down.
      * **CE:** Bootloader receives that string, saves to RAM, prints it back to screen.
3.  **Step 3 (Flash Writing):**
      * Combine: Send -\> Receive -\> Write to Flash -\> Jump.
