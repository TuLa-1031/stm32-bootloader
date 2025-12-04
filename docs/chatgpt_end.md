# 1) Recommended hardware — difficulty & why

(You already chose STM32; I’ll rank a handful of practical STM32 families/boards by difficulty.)

**Easy / good for first full-cycle bootloader (recommended start)**

* **STM32F4 (Nucleo-64 or Discovery)** — Cortex-M4.

  * Why: mature toolchain, good performance, lots of examples, ST-LINK onboard, many community resources.
  * Hardness: **low → medium**.

**Medium / more capabilities, adds complexity**

* **STM32F7 or STM32H7 (Discovery/Nucleo)** — much faster, more RAM/flash, caches, complex clocking, D-cache/MMU-like behavior for caches.

  * Why: good for advanced features (crypto accel, larger images, DMA, multi-bank flash).
  * Hardness: **medium → high** (cache, MPU, dual-bank flash handling).

**Hard / highly advanced (recommended if you want a *deep* project)**

* **STM32MP1 (Cortex-A + Cortex-M; runs Linux on A-core)** — requires booting Linux, building U-Boot, kernel, and coordination between secure boot on A-core and M-core.

  * Why: brings full OS image updates, partitioning, recovery, secure boot stacks (U-Boot, TF-A), eMMC/SD.
  * Hardness: **high → very high**.

**Special / security-focused**

* Boards with **Secure Element / ATECC** or **hardware TrustZone / Secure Boot support** (some H7 / MP1 variants). Integrating these increases difficulty (key provisioning, HSM flows).

**Recommendation for a 2-person team wanting both width and depth:**

* **Primary target:** STM32F4 or H7 (one board) — F4 if you want quicker progress; H7 if you want deeper low-level complexity (cache/dual-bank flash/crypto accel).
* **Optional second target (for extra depth):** STM32MP1 (one person focuses this later) — adds Linux, U-Boot, cross-domain boot issues and gives lots of material to split the project across both people while keeping integration work.

---

# 2) Types of bootloader & features you should consider (scope = big)

Make these features *requirements* or *stretch goals* depending on how large you want the project.

Core bootloader features:

* **Primary bootloader stage (BL1)** — minimal ROM/flash-resident stage that decides which image to run.
* **In-Application Bootloader (IAP) / Secondary bootloader (BL2)** — can accept firmware updates and write to flash.
* **Factory image / fallback / golden image** and **rollback protection**.
* **Image format & header**: version, size, CRC/SHA, signature, metadata.
* **Transport protocols**: UART/USART boot, USB DFU, CAN, Ethernet (TFTP/HTTP), SPI, SD card, or OTA via cellular/Wi-Fi (if available).
* **Secure boot**: signature verification of images (asymmetric crypto), optional encryption, anti-rollback.
* **A/B or slot-based updates** (switch pointers atomically).
* **Delta/patch updates** (binary diffs) — advanced.
* **Resiliency**: recover on power loss mid-update, watchdog integration, write-verify, retries.
* **Host tooling**: GUI/CLI flasher, signing tools, key management, integration into CI.
* **Diagnostics & logging**: serial logs, LED status, persistent error codes.
* **Debug & test harness**: automated flash/erase tests, hardware-in-the-loop.
* **Optional:** MCU secure features: TrustZone, secure elements, TPM-like chips, secure key storage.
* **Optional advanced:** encrypted filesystem images for Linux-capable targets, U-Boot integration, OEM provisioning flows.

---

# 3) Clear split of responsibilities (CS vs CE) — detailed tasks

Below I map tasks and deliverables for each role. Some tasks are collaborative — I mark them **(shared)**.

## Computer Science (CS) — focus: firmware architecture, protocols, signing, host tools, CI, testing software

**Architecture & firmware logic**

* Design the **boot flow** diagrams (state machine), image header format, error states, and update state machine.
* Implement the **bootloader state machine** (BL1/BL2 responsibilities) in C, with well-defined APIs.
* Implement **image parsing, validation, and signature verification** (mbedTLS / wolfSSL / mbedTLS-lite / MCUboot libs).
* Implement **A/B slot switching** and atomic activation.
* Implement **rollback protection** and version checks.

**Security & cryptography**

* Choose crypto primitives: RSA/ECC (e.g., ECDSA), AES-GCM or AES-CTR (for encryption), HMAC or SHA-256 for integrity.
* Implement **signature verification** using a proven library (mbedTLS, tinycrypt, or hardware crypto if available).
* Create a **key provisioning and signing workflow** (host-side) — how to sign images for staging vs production.

**Host tooling & automation**

* Build a **CLI flasher** and optional GUI (Python + PyQt / Electron / web app).
* Implement a **signing tool** (Python script using OpenSSL or cryptography library) and integrate into CI.
* Produce update packages (metadata + binary) and packaging rules.

**Build system & reproducibility**

* Use **cmake** / Makefiles / west / platformio — pick one; create reproducible builds, integrate toolchain (arm-none-eabi-gcc).
* Implement deterministic build steps, generate artifacts with checksums and signatures.

**Testing & CI**

* Unit tests for parsing/crypto logic (host-side tests), hardware-in-the-loop integration tests (use pyOCD/pytest).
* Set up CI pipeline (GitHub Actions / GitLab CI) to build, run static analysis, sign images, run unit tests.
* Fuzz tests for header parsing / malformed images.

**Documentation**

* Write spec: bootflow document, memory map, image format, key management plan, test plan, and runbook for recovery.

**Deliverables (CS)**

* Bootloader source (BL1/BL2) with documented APIs.
* Host sign/flash tools + scripts + CI config.
* Test suite and test reports.
* Detailed documentation (user + developer).

---

## Computer Engineering (CE) — focus: hardware bring-up, BSP, low-level flash, clocks, power, PCB, debug

**Hardware selection & bring-up**

* Select board(s): Nucleo/Discovery/H7/MP1. Order boards and required peripherals.
* Work out **power sequencing**, reset behavior, and boot pins. Document how BOOT0/BOOT1 (system memory) works on chosen MCU.
* Configure system clocks, PLL, caches (if H7), and flash latency.

**Low-level BSP & drivers**

* Implement or adapt Board Support Package (BSP): clock init, flash driver (handle bank swapping if dual-bank), watchdog, external flash if used (QSPI).
* Implement **flash write/erase/verify** that safely handles partial writes and power-loss cases. For dual-bank chips implement safe swap.
* Integrate ST's HAL or LL or write minimal direct register drivers where performance/size matters.

**Debugging, test hardware**

* Provide JTAG/SWD debug access, logic analyzer setups, wiring diagrams for UART/USB/CAN.
* Design hardware test fixtures (e.g., pogo pins), and create hardware-in-loop harness.
* Optionally design a simple custom PCB if needed (to test boot pins, eMMC, external flash).

**Security hardware**

* Integrate secure element (ATECC608A) or implement hardware key storage for secure boot if required. Handle provisioning.
* If using STM32 secure features (e.g., secure boot on H7/MP1), configure secure/non-secure partitions (TrustZone or TF-M) — coordinate with CS.

**Validation & reliability**

* Test flash endurance, power-fail during write, brownout behavior, and watchdog interactions.
* Implement hardware-level protections for boot pins and debug interfaces if needed.

**Deliverables (CE)**

* BSP with tested flash/rw drivers + board schematics and wiring docs.
* Test jig + scripts to run hardware tests.
* Hardware validation report (power, reset, clock, flash reliability).
* If applicable: PCB files, BOM, provisioning procedure for secure elements.

---

## Shared responsibilities (both)

* **System design review** (boot flow, memory map).
* **Integration tests**: CS validates correct cryptographic validation on hardware; CE validates flash sequences.
* **Failure-mode analysis and creating recovery procedures**.
* **Demo / presentation** and final documentation.

---

# 4) Concrete learning resources (documents, books, tutorials) — organized by topic

### Official STM / vendor docs (must-read)

* **STM32 Reference Manual** for the chosen MCU (read relevant chapters: Reset & Clock, Flash memory interface, Option Bytes, Boot modes, Power & Reset).
* **STM32 datasheet** for electrical characteristics and pinout.
* **ST application notes on boot and in-application programming** (search ST’s website for “STM32 system bootloader”, “In-application programming (IAP)”, and “dual bank flash”).
* **STM32CubeIDE & STM32CubeProgrammer user guides** (for flashing and debug).

> Tip: Always read the flash controller and option bytes sections carefully for safe update semantics.

### Books

* **Mastering STM32** — Carmine Noviello. (Deep, practical STM32 programming; great for bootloader-level details.)
* **The Definitive Guide to ARM® Cortex®-M3 and Cortex®-M4 Processors** — Joseph Yiu. (Cortex internals, exceptions, memory model)
* **Embedded Systems: Introduction to ARM Cortex-M Microcontrollers** — Jonathan Valvano (good for interrupts/real-time).
* **Practical Reverse Engineering / Secure Boot literature** — for security section reading.

### Open-source projects & reference implementations to study

* **MCUboot** — widely used open-source secure bootloader (study image format, signature verification, A/B).
* **ST’s X-CUBE examples** and **STM32Cube firmware packages** (example projects for USB DFU, UART boot, etc.).
* **U-Boot / TF-A** (if you go STM32MP1 or Linux path) — study U-Boot update flows and secure boot integration.
* **mbedTLS** examples for embedded crypto.

### Tutorials & articles (practical)

* Tutorials on **USB DFU** for STM32, **UART boot protocols**, **CAN boot** — search community blogs and ST forum posts.
* “Designing a Robust In-Application Bootloader” — blog posts and conference talks (search for embedded bootloader design patterns).

### Tools & utilities to learn

* **arm-none-eabi toolchain**, **GDB**, **OpenOCD**, **stlink/v2 utilities**, **STM32CubeIDE**.
* **OpenSSL** or Python's **cryptography** for host-side signing.
* **pytest** / **pytest-embedded** and **pyOCD** for tests.
* **Logic analyzer usage** (Saleae or clones) for protocol debug.

---

# 5) Concrete artifacts you should produce (project outputs)

* **Bootloader specification document** (diagrams, state machines, image formats, failure modes).
* **Memory map and linker scripts** — annotated, with option bytes and flash partitioning.
* **Flash driver + BSP** — tested and reproducible.
* **Bootloader source code** with clear module boundaries and unit tests where possible.
* **Host signing & flashing tools** plus CI hooks to produce signed firmware images.
* **Test suite** (unit + integration + hardware-in-loop), test reports.
* **Security design doc** (key lifecycle, provisioning, key revocation, rollback protection).
* **Demo plan & video** showing successful update, failed update/rescue, and secure verification.
* **User & developer manuals**.

---

# 6) Testing & validation checklist (be exhaustive)

**Functional tests**

* Boot from factory image.
* Update over each transport (UART, USB DFU, SD/flash).
* Verify signature verification works (good & bad signatures).
* Verify rollback protection.
* A/B slot switching and atomic activation.

**Robustness**

* Power loss during download, power loss during flash write — device must recover.
* Brownout reset handling.
* Watchdog interaction during update.
* Flash wear / erase cycles test for durability.

**Security**

* Tamper test: corrupt header, tamper image → must reject.
* Key revocation / provisioning flows.
* Debug interface locking (if required).

**Performance**

* Time to verify signature, time to swap banks, memory usage, CPU load during update.
* Boot time metrics before/after changes.

**Regression & CI**

* Reproducible builds in CI producing identical signed artifacts.
* Automated firmware signing & upload to test devices.

---

# 7) Suggested project phases & milestones (no time estimates — only phases)

* **Phase A — Research & design**: choose MCU(s), define boot flow, image format, memory map.
* **Phase B — BSP & hardware bring-up**: clocks, flash driver, debug harness.
* **Phase C — Minimal bootloader**: implement minimal boot decision + boot an application image.
* **Phase D — Update path**: add IAP, host flasher, packaging.
* **Phase E — Security**: add signature verification and test cryptographic flows.
* **Phase F — Resiliency & advanced features**: A/B updates, rollback, delta updates.
* **Phase G — Optional advanced**: MP1/Linux, U-Boot integration, secure elements.
* **Phase H — Testing & docs**: finalize test suites, produce documentation, demos.

---

# 8) Example Division of Tasks in more granular sprint-style lists (for two people working in parallel)

### Person A — CS (primary)

1. Draft the **bootloader spec** (image header structure, metadata, state machine).
2. Implement **image parser & signature verification** module (mbedTLS).
3. Build **host signing & flashing tool** (CLI + optionally GUI).
4. Add unit tests for format parser and host tools.
5. Integrate signed build artifacts into CI pipeline.

### Person B — CE (primary)

1. Perform **board bring-up**: clocks, flash init, SWD access.
2. Implement **flash driver** with atomic write/verify and bank swap support.
3. Implement physical transport handlers (USB DFU example or UART XMODEM) and make sure data path reaches bootloader logic.
4. Create hardware test fixtures and run failure-mode tests (power loss during write).
5. Document hardware validations and update BSP.

### Collaboration points (both)

* Agree on **image format and signature schema**.
* Integration session: flash signed image with host tool, verify boots on hardware.
* Security review: key management flow and provisioning.
* Run integrated tests and produce demo.

---

# 9) Pitfalls, edge-cases & gotchas (call these out carefully)

* **Partial flash writes & power loss**: naive erase/write sequences can brick device. Always design for atomic switch or two-slot strategies.
* **Option bytes & boot pins**: accidentally setting option bytes can lock you out or change boot behavior — document and script option byte changes.
* **Cache & MPU** (H7/F7): caches can make flash update semantics non-obvious (must flush/invalidate caches).
* **Debugger attachment vs secure boot**: locking debug pins can make development harder — stagger locking to production phase.
* **Key provisioning**: mismanaging keys is catastrophic; plan a secure provisioning and backup flow.
* **Image size & flash layout**: ensure there's enough spare flash for two slots + rollback.
* **Interrupts during flash**: keep interrupt-safe flash sequences.
* **CRC vs signature**: CRC only detects corruption, not authenticity. Use both (CRC for quick check, signature for auth).
* **Time/entropy for crypto**: some MCUs lack RNG — plan for TRNG or software entropy seeding.
* **Hardware differences between chips**: code that runs on F4 may need changes for H7 or MP1 (e.g., flash drivers, cache handling).

---

# 10) Minimum required toolchain & recommended extras

* **Required:** arm-none-eabi-gcc, GDB, ST-LINK or SEGGER J-Link, STM32CubeIDE or VS Code + PlatformIO, STM32CubeProgrammer, OpenOCD or stlink-cli.
* **Recommended:** mbedTLS, MCUboot (reference design), pyOCD, pytest, Logic Analyzer (Saleae clones), ATECC provisioning tools if using secure element.
* **Host:** Python (3.10+), PyCryptodome / cryptography, OpenSSL.

---

# 11) Example image header (conceptual) — share/add to spec

(High level — you’ll define exact bytes later)

* Magic (4 bytes)
* Version (1)
* Image length (4)
* Flags (A/B, encrypted) (1)
* Hash (SHA-256) (32)
* Signature (ECDSA / RSA) (variable)
* Metadata (timestamp, monotonic counter, vendor id)
* Optional encryption IV

---

# 12) Final checklist before you start coding

* Choose the **exact STM32 part number** and board variant.
* Agree image format & cryptography primitives.
* Reserve flash layout and write a linker script.
* Decide transports to support (start with 1: UART or USB DFU).
* Establish CI & signing workflow early.
* Agree on development policy for locking debug interfaces & secure features (staged).