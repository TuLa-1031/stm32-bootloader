# Kế hoạch Dự án Bootloader cho 2 Người

Để tôi giúp bạn cấu trúc dự án bootloader này một cách toàn diện cho các thành viên nhóm CS và CE của bạn.

## 🎯 Tổng quan Dự án

Một bootloader là firmware chạy trước ứng dụng chính, xử lý các tác vụ như:
- Khởi tạo phần cứng
- Cập nhật firmware (OTA hoặc qua USB/UART)
- Xác minh bảo mật
- Lựa chọn ứng dụng và khởi động

Cho 2 người trong vài tháng, bạn cần **độ phức tạp và phạm vi đủ lớn**.

## 🔧 Lựa chọn Phần cứng

### **Đề xuất: Dòng STM32H7** (Độ khó cao, tính năng phong phú)

**Tại sao STM32H7?**
- Dual-core (Cortex-M7 + M4) - tạo ra sự phân chia công việc tự nhiên
- Hỗ trợ bộ nhớ ngoài (QSPI flash, SDRAM)
- Tính năng bảo mật nâng cao (TrustZone, secure boot)
- Nhiều giao diện giao tiếp
- Đủ phức tạp cho 2 người

**Board cụ thể: STM32H747I-DISCO** (~$70)
- 2MB Flash, 1MB RAM
- Màn hình LCD cảm ứng
- QSPI flash
- USB, Ethernet, thẻ SD
- Audio codec

**Thay thế: STM32F7** (Độ khó trung bình-cao)
- Đơn lõi nhưng vẫn rất mạnh
- Bộ ngoại vi tốt
- Dễ hơn một chút so với H7

---

## 👥 Phân chia Công việc

### **Người 1: CS (Khoa học Máy tính) - Tập trung Phần mềm/Giao thức**

#### Trách nhiệm:
1. **Tầng Giao thức Giao tiếp**
   - Thiết kế giao thức cập nhật firmware
   - Triển khai USB DFU (Device Firmware Update - Cập nhật Firmware Thiết bị)
   - Giao thức bootloader UART/CAN
   - Đóng gói gói tin, kiểm tra CRC
   - Công cụ cập nhật phía host (Python/C++)

2. **Hệ thống Tệp tin & Quản lý Bộ nhớ**
   - Driver QSPI flash ngoài
   - Hệ thống tệp tin đơn giản (FAT hoặc tùy chỉnh)
   - Thuật toán wear leveling (cân bằng mài mòn)
   - Sơ đồ phân vùng bộ nhớ

3. **Tầng Bảo mật**
   - Mã hóa firmware (AES)
   - Xác minh chữ ký số
   - Lưu trữ khóa bảo mật
   - Bảo vệ rollback (khôi phục phiên bản cũ)

4. **Công cụ Host**
   - GUI cập nhật firmware trên PC/Mac
   - Công cụ đóng gói binary
   - Scripts kiểm thử

#### Tài nguyên Học tập:
- **Giao thức USB DFU**: 
  - Đặc tả USB DFU 1.1 (usb.org)
  - AN3156 - STM32 USB DFU bootloader (STMicroelectronics)
- **Mật mã học**:
  - "Practical Cryptography" của Ferguson & Schneier
  - Tài liệu mbedTLS
  - Tài liệu thư viện mật mã nhúng wolfSSL
- **Giao thức**:
  - "Serial Port Complete" của Jan Axelson
  - Đặc tả giao thức XMODEM/YMODEM
- **Phát triển Công cụ**:
  - PyQt5 hoặc Tkinter cho GUI
  - Thư viện pyserial, pyusb

---

### **Người 2: CE (Kỹ thuật Máy tính) - Tập trung Phần cứng/Mức thấp**

#### Trách nhiệm:
1. **Hardware Abstraction Layer - HAL (Tầng Trừu tượng Phần cứng)**
   - Driver bộ nhớ Flash (nội bộ)
   - Driver QSPI flash
   - Cấu hình GPIO, Clock
   - Khởi tạo ngoại vi
   - Mã khởi động bootloader

2. **Quản lý Boot**
   - Relocation (tái định vị) bảng vector
   - Quản lý flash dual-bank (hai ngân hàng)
   - Xác minh ứng dụng
   - Chế độ khôi phục an toàn
   - Tích hợp watchdog timer

3. **Giao diện Phần cứng**
   - Giao diện bootloader UART
   - Tầng phần cứng USB
   - Lựa chọn chế độ boot bằng nút/LED
   - Tùy chọn boot từ thẻ SD

4. **Cơ sở hạ tầng Debug & Kiểm thử**
   - Thiết lập debug JTAG/SWD
   - Fixtures kiểm thử phần cứng
   - Profiling hiệu năng

#### Tài nguyên Học tập:
- **Kiến trúc ARM Cortex-M**:
  - "The Definitive Guide to ARM Cortex-M7" của Joseph Yiu
  - ARM Cortex-M7 Technical Reference Manual
- **Đặc thù STM32**:
  - STM32H7 Reference Manual (RM0433)
  - STM32H7 Programming Manual (PM0253)
  - AN2606 - Chế độ boot bộ nhớ hệ thống vi điều khiển STM32
  - AN4657 - Lập trình trong ứng dụng STM32
- **Bộ nhớ Flash**:
  - Hiểu bộ nhớ flash (ghi chú ứng dụng Micron/Cypress)
  - Đặc tả giao thức QSPI
- **Thiết kế Bootloader**:
  - "Embedded Systems Architecture" của Daniele Lacamera (Chương về bootloaders)
  - "Making Embedded Systems" của Elecia White

---

## 📚 Tài nguyên Học tập Chung

### Tài liệu Thiết yếu:
1. **Tài liệu STM32H7 HAL** - STMicroelectronics
2. **Tài liệu CMSIS** - ARM
3. **Kiểm soát Phiên bản Git** - Sách Pro Git (miễn phí trực tuyến)
4. **Hệ thống Build**: 
   - Hướng dẫn GNU Make
   - CMake cho hệ thống nhúng

### Sách:
- **"Mastering STM32"** của Carmine Noviello (toàn diện)
- **"Embedded Software Development for Safety-Critical Systems"** của Chris Hobbs

### Khóa học Trực tuyến:
- FastBit Embedded Brain Academy (đặc thù STM32)
- Khóa học Hệ thống Nhúng (edX/Coursera)

---

## 🏗️ Các Giai đoạn Dự án (Thời gian Đề xuất: 4-6 tháng)

### Giai đoạn 1: Nền tảng (Tuần 1-3)
- **Cả hai**: Thiết lập môi trường, toolchain, blink LED cơ bản
- **CE**: Hiểu sơ đồ bộ nhớ STM32, linker scripts
- **CS**: Nghiên cứu các giao thức cập nhật firmware

### Giai đoạn 2: Bootloader Cơ bản (Tuần 4-7)
- **CE**: Bootloader đơn giản nhảy đến ứng dụng
- **CS**: Giao thức giao tiếp UART cơ bản
- **Tích hợp**: Cập nhật firmware qua UART (không bảo mật)

### Giai đoạn 3: Tính năng Nâng cao (Tuần 8-12)
- **CE**: Flash dual-bank, chế độ khôi phục, driver QSPI
- **CS**: USB DFU, mã hóa, xác minh chữ ký
- **Tích hợp**: Cập nhật firmware bảo mật

### Giai đoạn 4: Hoàn thiện & Kiểm thử (Tuần 13-16)
- **CS**: Công cụ GUI host, kiểm thử tự động
- **CE**: Kiểm thử stress phần cứng, xử lý trường hợp biên
- **Cả hai**: Tài liệu, review code, tối ưu hóa

---

## 🎯 Tính năng Chính cần Triển khai

### Tính năng Cốt lõi (Phải có):
1. ✅ Boot ứng dụng từ flash
2. ✅ Cập nhật firmware qua UART
3. ✅ Cập nhật firmware qua USB (DFU)
4. ✅ Kiểm tra toàn vẹn firmware (CRC/hash)
5. ✅ Chế độ khôi phục (nhấn nút trong lúc boot)

### Tính năng Nâng cao (Nên có):
6. ✅ Xác minh chữ ký số
7. ✅ Firmware mã hóa
8. ✅ Cập nhật dual-bank (phân vùng A/B)
9. ✅ Khả năng rollback
10. ✅ Lưu trữ flash ngoài

### Tính năng Thêm (Tốt nếu có):
11. ⭐ Over-the-air (OTA) qua Ethernet/WiFi
12. ⭐ Cập nhật Delta (cập nhật vi sai)
13. ⭐ Boot đa ứng dụng (menu boot)
14. ⭐ Mở khóa debug bảo mật
15. ⭐ Nâng cấp hiện trường của chính bootloader

---

## 🛠️ Công cụ Phát triển

### Bắt buộc:
- **IDE**: STM32CubeIDE (miễn phí) hoặc Keil MDK
- **Debugger**: ST-Link V2/V3
- **Kiểm soát Phiên bản**: Git + GitHub/GitLab
- **Terminal Nối tiếp**: PuTTY, Tera Term, hoặc CoolTerm
- **Phân tích USB**: Wireshark với USBPcap (để debug USB)

### Tùy chọn nhưng Hữu ích:
- Logic analyzer (Saleae Logic, ~$100)
- Oscilloscope (để debug tín hiệu)
- SEGGER J-Link debugger (tốt hơn ST-Link)

---

## 📋 Quy trình Cộng tác

1. **Sử dụng Git với các nhánh tính năng**
   - CE làm việc trên nhánh `hardware`
   - CS làm việc trên nhánh `protocol`
   - Merge vào `main` sau khi review

2. **Họp đồng bộ hàng tuần**
   - Xem xét tiến độ
   - Thảo luận điểm tích hợp
   - Lập kế hoạch tuần tiếp theo

3. **Tài liệu**
   - Duy trì tài liệu thiết kế (Google Docs/Notion)
   - Comment code và doxygen
   - Tài liệu đặc tả API

4. **Review Code**
   - Mỗi người review pull request của người kia
   - Học hỏi từ code của nhau

---

## ⚠️ Cạm bẫy Thường gặp cần Tránh

1. **Chồng chéo bộ nhớ**: Ứng dụng ghi đè bootloader
2. **Stack overflow**: Stack bootloader quá nhỏ
3. **Xung đột ngắt**: Không vô hiệu hóa ngắt trước khi nhảy
4. **Khóa flash**: Quên mở khóa flash trước khi ghi
5. **Watchdog**: Không xử lý watchdog trong các hoạt động dài
6. **Bảng vector**: Không tái định vị bảng vector đúng cách

---

## 🎓 Tiêu chí Thành công

Đến cuối dự án, bạn nên có:
- ✅ Bootloader hoạt động trên phần cứng
- ✅ Khả năng cập nhật firmware bảo mật
- ✅ Công cụ PC host để cập nhật
- ✅ Tài liệu đầy đủ
- ✅ Video demo
- ✅ Repository GitHub với code sạch
- ✅ Bộ kiểm thử và kết quả

---

## 🚀 Bắt đầu (Bước đầu tiên)

1. **Đặt mua phần cứng** (STM32H747I-DISCO)
2. **Cài đặt STM32CubeIDE** và drivers
3. **Chạy ví dụ "Blink LED"** để xác minh thiết lập
4. **Đọc 3 chương đầu** của tài liệu tham khảo STM32H7
5. **Thiết lập repository Git** với README
6. **Tạo timeline dự án** trong Trello/Jira

---

Phạm vi này **đủ lớn cho 2 người** làm việc 3-6 tháng với chiều sâu tốt (nội bộ bootloader, bảo mật, giao thức) và chiều rộng (nhiều giao diện, công cụ host, tích hợp phần cứng). Sự phân chia CS/CE tận dụng điểm mạnh của mỗi người trong khi yêu cầu cộng tác tại các điểm tích hợp.
