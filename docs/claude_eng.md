# Bootloader Project Plan for 2 People

Let me help you structure this bootloader project comprehensively for your CS and CE team members.

## 🎯 Project Overview

A bootloader is firmware that runs before the main application, handling tasks like:
- Hardware initialization
- Firmware updates (OTA or via USB/UART)
- Security verification
- Application selection and boot

For 2 people over several months, you need **sufficient complexity and scope**.

## 🔧 Hardware Selection

### **Recommended: STM32H7 series** (High difficulty, rich features)

**Why STM32H7?**
- Dual-core (Cortex-M7 + M4) - creates natural work division
- External memory support (QSPI flash, SDRAM)
- Advanced security features (TrustZone, secure boot)
- Multiple communication interfaces
- Complex enough for 2 people

**Specific board: STM32H747I-DISCO** (~$70)
- 2MB Flash, 1MB RAM
- LCD touchscreen
- QSPI flash
- USB, Ethernet, SD card
- Audio codec

**Alternative: STM32F7** (Medium-high difficulty)
- Single core but still very capable
- Good peripheral set
- Slightly easier than H7

---

## 👥 Work Distribution

### **Person 1: CS (Computer Science) - Software/Protocol Focus**

#### Responsibilities:
1. **Communication Protocol Layer**
   - Design firmware update protocol
   - Implement USB DFU (Device Firmware Update)
   - UART/CAN bootloader protocol
   - Packet framing, CRC checking
   - Host-side updater tool (Python/C++)

2. **Filesystem & Memory Management**
   - External QSPI flash driver
   - Simple filesystem (FAT or custom)
   - Wear leveling algorithms
   - Memory partitioning scheme

3. **Security Layer**
   - Firmware encryption (AES)
   - Digital signature verification
   - Secure key storage
   - Rollback protection

4. **Host Tools**
   - PC/Mac firmware updater GUI
   - Binary packaging tools
   - Testing scripts

#### Learning Resources:
- **USB DFU Protocol**: 
  - USB DFU 1.1 Specification (usb.org)
  - AN3156 - STM32 USB DFU bootloader (STMicroelectronics)
- **Cryptography**:
  - "Practical Cryptography" by Ferguson & Schneier
  - mbedTLS documentation
  - wolfSSL embedded crypto library docs
- **Protocols**:
  - "Serial Port Complete" by Jan Axelson
  - XMODEM/YMODEM protocol specifications
- **Tools Development**:
  - PyQt5 or Tkinter for GUI
  - pyserial, pyusb libraries

---

### **Person 2: CE (Computer Engineering) - Hardware/Low-level Focus**

#### Responsibilities:
1. **Hardware Abstraction Layer (HAL)**
   - Flash memory driver (internal)
   - QSPI flash driver
   - GPIO, Clock configuration
   - Peripheral initialization
   - Bootloader startup code

2. **Boot Management**
   - Vector table relocation
   - Dual-bank flash management
   - Application verification
   - Safe boot recovery mode
   - Watchdog timer integration

3. **Hardware Interfaces**
   - UART bootloader interface
   - USB hardware layer
   - Button/LED boot mode selection
   - SD card boot option

4. **Debugging & Testing Infrastructure**
   - JTAG/SWD debugging setup
   - Hardware test fixtures
   - Performance profiling

#### Learning Resources:
- **ARM Cortex-M Architecture**:
  - "The Definitive Guide to ARM Cortex-M7" by Joseph Yiu
  - ARM Cortex-M7 Technical Reference Manual
- **STM32 Specific**:
  - STM32H7 Reference Manual (RM0433)
  - STM32H7 Programming Manual (PM0253)
  - AN2606 - STM32 microcontroller system memory boot mode
  - AN4657 - STM32 in-application programming
- **Flash Memory**:
  - Understanding flash memory (Micron/Cypress app notes)
  - QSPI protocol specifications
- **Bootloader Design**:
  - "Embedded Systems Architecture" by Daniele Lacamera (Chapter on bootloaders)
  - "Making Embedded Systems" by Elecia White

---

## 📚 Shared Learning Resources

### Essential Documentation:
1. **STM32H7 HAL Documentation** - STMicroelectronics
2. **CMSIS Documentation** - ARM
3. **Git Version Control** - Pro Git book (free online)
4. **Build Systems**: 
   - GNU Make tutorial
   - CMake for embedded systems

### Books:
- **"Mastering STM32"** by Carmine Noviello (comprehensive)
- **"Embedded Software Development for Safety-Critical Systems"** by Chris Hobbs

### Online Courses:
- FastBit Embedded Brain Academy (STM32 specific)
- Embedded Systems course (edX/Coursera)

---

## 🏗️ Project Phases (Suggested Timeline: 4-6 months)

### Phase 1: Foundation (Weeks 1-3)
- **Both**: Environment setup, toolchain, basic blink LED
- **CE**: Understand STM32 memory map, linker scripts
- **CS**: Study firmware update protocols

### Phase 2: Basic Bootloader (Weeks 4-7)
- **CE**: Simple bootloader that jumps to application
- **CS**: Basic UART communication protocol
- **Integration**: UART-based firmware update (no security)

### Phase 3: Advanced Features (Weeks 8-12)
- **CE**: Dual-bank flash, recovery mode, QSPI driver
- **CS**: USB DFU, encryption, signature verification
- **Integration**: Secure firmware updates

### Phase 4: Polish & Testing (Weeks 13-16)
- **CS**: Host GUI tool, automated testing
- **CE**: Hardware stress testing, edge case handling
- **Both**: Documentation, code review, optimization

---

## 🎯 Key Features to Implement

### Core Features (Must Have):
1. ✅ Boot application from flash
2. ✅ UART firmware update
3. ✅ USB firmware update (DFU)
4. ✅ Firmware integrity check (CRC/hash)
5. ✅ Recovery mode (button press during boot)

### Advanced Features (Should Have):
6. ✅ Digital signature verification
7. ✅ Encrypted firmware
8. ✅ Dual-bank update (A/B partitions)
9. ✅ Rollback capability
10. ✅ External flash storage

### Extra Features (Nice to Have):
11. ⭐ Over-the-air (OTA) via Ethernet/WiFi
12. ⭐ Delta updates (differential updates)
13. ⭐ Multi-application boot (boot menu)
14. ⭐ Secure debug unlock
15. ⭐ Field upgrade of bootloader itself

---

## 🛠️ Development Tools

### Required:
- **IDE**: STM32CubeIDE (free) or Keil MDK
- **Debugger**: ST-Link V2/V3
- **Version Control**: Git + GitHub/GitLab
- **Serial Terminal**: PuTTY, Tera Term, or CoolTerm
- **USB Analyzer**: Wireshark with USBPcap (for debugging USB)

### Optional but Useful:
- Logic analyzer (Saleae Logic, ~$100)
- Oscilloscope (for signal debugging)
- SEGGER J-Link debugger (better than ST-Link)

---

## 📋 Collaboration Workflow

1. **Use Git with feature branches**
   - CE works on `hardware` branch
   - CS works on `protocol` branch
   - Merge to `main` after review

2. **Weekly sync meetings**
   - Review progress
   - Discuss integration points
   - Plan next week

3. **Documentation**
   - Maintain design document (Google Docs/Notion)
   - Code comments and doxygen
   - API specification document

4. **Code Review**
   - Each person reviews the other's pull requests
   - Learn from each other's code

---

## ⚠️ Common Pitfalls to Avoid

1. **Memory overlap**: Application overwrites bootloader
2. **Stack overflow**: Bootloader stack too small
3. **Interrupt conflicts**: Not disabling interrupts before jump
4. **Flash locking**: Forgetting to unlock flash before write
5. **Watchdog**: Not handling watchdog during long operations
6. **Vector table**: Not relocating vector table correctly

---

## 🎓 Success Criteria

By project end, you should have:
- ✅ Working bootloader on hardware
- ✅ Secure firmware update capability
- ✅ Host PC tool for updates
- ✅ Complete documentation
- ✅ Demonstration video
- ✅ GitHub repository with clean code
- ✅ Test suite and results

---

## 🚀 Getting Started (First Steps)

1. **Order hardware** (STM32H747I-DISCO)
2. **Install STM32CubeIDE** and drivers
3. **Run "Blink LED" example** to verify setup
4. **Read first 3 chapters** of STM32H7 reference manual
5. **Set up Git repository** with README
6. **Create project timeline** in Trello/Jira

---

This scope is **substantial enough for 2 people** working 3-6 months with good depth (bootloader internals, security, protocols) and width (multiple interfaces, host tools, hardware integration). The CS/CE division leverages each person's strengths while requiring collaboration at integration points.