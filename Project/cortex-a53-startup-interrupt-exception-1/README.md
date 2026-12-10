# Cortex-A53 Bare Metal Learning Project

## GIC and Timer Interrupt Framework based GICv2

---

# Objective

Create a Cortex-A53 bare-metal application that:

- Boots from `_start`
- Initializes the stack
- Installs `VBAR_EL1`
- Initializes the ARM GICv2 register layer
- Initializes the GIC distributor and CPU interface
- Routes a timer PPI through the exception framework
- Dispatches interrupt ID 30 to a registered handler
- Acknowledges and completes interrupts
- Builds successfully into `kernel.elf`

The completed interrupt path is:

```text
Generic Timer PPI
  |
  v
GIC Distributor
  |
  v
GIC CPU Interface
  |
  v
Current EL IRQ vector
  |
  v
exception_entry.S
  |
  v
ExceptionManager_HandleIrq()
  |
  v
InterruptController::Dispatch()
  |
  v
TimerHandler()
```

This phase does not require UART or external device drivers.

---

# Development Environment

## OS

```text
Windows 11
```

## IDE

```text
VS Code
```

## Compiler

```text
Arm GNU Toolchain

arm-gnu-toolchain-16.2.rel1

aarch64-none-elf-gcc
aarch64-none-elf-g++
```

## Build System

```text
CMake
Ninja
```

Verify the tools:

```powershell
aarch64-none-elf-gcc --version
cmake --version
ninja --version
```

---

# Project Structure

```text
cortex-a53-startup-exception-phase2/

├── CMakeLists.txt
├── toolchain-aarch64.cmake
├── main.cpp
├── README.md

├── startup/
│   ├── startup.S
│   ├── vectors.S
│   ├── exception_entry.S
│   └── linker.ld

├── arch/
│   ├── exception_frame.hpp
│   ├── exception_manager.hpp
│   ├── exception_manager.cpp
│   └── exception_handlers.cpp

├── gic/
│   ├── gic_registers.hpp
│   ├── gic_distributor.hpp
│   ├── gic_distributor.cpp
│   ├── gic_cpu_interface.hpp
│   ├── gic_cpu_interface.cpp
│   ├── gic_driver.hpp
│   └── gic_driver.cpp

├── interrupts/
│   ├── isr.hpp
│   ├── interrupt_controller.hpp
│   └── interrupt_controller.cpp

├── timer/
│   ├── generic_timer.hpp
│   └── generic_timer.cpp

├── application/
│   ├── timer_handler.hpp
│   └── timer_handler.cpp

└── docs/
    ├── instruction.md
    ├── design.md
    ├── image.png
    └── interrupt.png
```

---

# Toolchain File

File:

```text
toolchain-aarch64.cmake
```

```cmake
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR aarch64)

set(CMAKE_C_COMPILER
    "aarch64-none-elf-gcc")

set(CMAKE_CXX_COMPILER
    "aarch64-none-elf-g++")

set(CMAKE_ASM_COMPILER
    "aarch64-none-elf-gcc")

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
```

Adjust the compiler paths only if the toolchain is not available on `PATH`.

---

# CMake Build File

File:

```text
CMakeLists.txt
```

Important settings:

```cmake
cmake_minimum_required(VERSION 3.20)

project(
    CortexA53Phase1
    LANGUAGES C CXX ASM
)

set(CMAKE_EXECUTABLE_SUFFIX ".elf")
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

enable_language(ASM)
```

The executable includes all startup, architecture, GIC, interrupt, timer, and application sources:

```cmake
add_executable(
    kernel

    main.cpp

    startup/startup.S
    startup/vectors.S
    startup/exception_entry.S

    application/timer_handler.cpp

    arch/exception_manager.cpp
    arch/exception_handlers.cpp

    interrupts/interrupt_controller.cpp

    gic/gic_distributor.cpp
    gic/gic_cpu_interface.cpp
    gic/gic_driver.cpp

    timer/generic_timer.cpp
)
```

The project is freestanding and does not use a hosted runtime:

```cmake
target_include_directories(
    kernel
    PRIVATE
    ${CMAKE_SOURCE_DIR}
)

target_compile_options(
    kernel
    PRIVATE
    -mcpu=cortex-a53
    -ffreestanding
    -nostdlib
)

target_link_options(
    kernel
    PRIVATE
    -nostdlib
    -nostartfiles
    -T${CMAKE_SOURCE_DIR}/startup/linker.ld
)
```

---

# Startup Flow

```text
RESET
  |
  v
_start
  |
  v
Initialize SP from __stack_top
  |
  v
Load and install VBAR_EL1
  |
  v
Initialize GIC and register timer handler
  |
  v
main()
  |
  v
Start periodic timer
  |
  v
WFI loop
```

---

# startup.S

`_start`:

- Sets `SP` to `__stack_top`
- Loads the `vectors` symbol
- Writes the vector base address to `VBAR_EL1`
- Executes an instruction synchronization barrier
- Branches to `main()`

Relevant operations:

```asm
ldr x0, =__stack_top
mov sp, x0

ldr x0, =vectors
msr VBAR_EL1, x0
isb

bl main
```

If `main()` returns, `_start` enters a WFE loop.

---

# vectors.S

The vector table is aligned to 2 KB and contains separate entries for the AArch64 exception classes.

This Phase keeps the unused entries as infinite loops and routes the **Current EL with SPx IRQ** entry to:

```asm
IrqCurrentEL_SPX
```

That entry corresponds to index 6 in the 16-entry ARM exception vector layout.

---

# exception_entry.S

The IRQ entry saves the registers needed by the exception stub, calls `ExceptionManager_HandleIrq()`, restores the registers, and executes `eret`:

```asm
IrqCurrentEL_SPX:
    stp x0, x1, [sp, #-16]!

    bl ExceptionManager_HandleIrq

    ldp x0, x1, [sp], #16

    eret
```

This implementation saves the scratch registers used by the stub. Future phases may extend it to a complete process exception frame.

---

# GIC Register Layer

File:

```text
gic/gic_registers.hpp
```

This file defines:

- GICv2 distributor and CPU interface register offsets
- Distributor and CPU interface base addresses
- 32-bit MMIO read/write helpers
- DSB and ISB barrier helpers
- Interrupt ID constants

The current educational QEMU Virt addresses are:

```text
Distributor:  0x08000000
CPU Interface: 0x08010000
```

These addresses are platform-specific and must match the target board or emulator.

---

# GIC Distributor

`GicDistributor` configures interrupts in the distributor:

- Enables the distributor
- Enables a specific interrupt
- Disables a specific interrupt
- Sets interrupt priority
- Routes an interrupt to the current CPU

Relevant operations include:

- `GICD_CTLR`
- `GICD_ISENABLER`
- `GICD_ICENABLER`
- `GICD_IPRIORITYR`
- `GICD_ITARGETSR`

The Generic Timer Non-secure PPI is interrupt ID:

```cpp
InterruptId::GenericTimerNonSecure // 30
```

---

# GIC CPU Interface

`GicCpuInterface` initializes and operates the CPU interface:

- Sets the priority mask with `GICC_PMR`
- Sets binary point with `GICC_BPR`
- Enables the CPU interface with `GICC_CTLR`
- Reads `GICC_IAR` during interrupt acknowledgment
- Writes `GICC_EOIR` when interrupt handling completes

The CPU interface is initialized by `GicDriver::Initialize()`.

---

# GIC Driver

`GicDriver` combines the distributor and CPU interface:

```cpp
GicDriver gic;
gic.Initialize();
```

It provides:

```cpp
EnableInterrupt(interruptId)
DisableInterrupt(interruptId)
SetPriority(interruptId, priority)
AcknowledgeInterrupt()
EndOfInterrupt(interruptId)
```

`ExceptionManager_HandleIrq()` creates a driver instance and uses it to acknowledge and complete the active interrupt.

---

# Interrupt Controller

File:

```text
interrupts/interrupt_controller.cpp
```

The interrupt controller contains up to 256 handler slots:

```cpp
static constexpr uint32_t MaxInterrupts = 256U;
```

A handler is registered in `main()`:

```cpp
InterruptController::Instance().RegisterHandler(
    InterruptId::GenericTimerNonSecure,
    TimerHandler);
```

A received interrupt ID is dispatched through:

```cpp
InterruptController::Instance().Dispatch(interruptId);
```

If no handler exists for an interrupt ID, dispatch returns safely.

---

# Generic Timer

File:

```text
timer/generic_timer.cpp
```

The timer implementation uses the ARMv8 generic timer registers:

- `CNTFRQ_EL0` - timer frequency
- `CNTP_TVAL_EL0` - timer interval
- `CNTP_CTL_EL0` - timer enable and status

A periodic timer is started with:

```cpp
GenericTimer timer;
timer.StartPeriodic(1000000U);
```

This sets `CNTP_TVAL_EL0`, then enables `CNTP_CTL_EL0`.

The timer is identified by GIC interrupt ID 30:

```text
GenericTimerNonSecure = 30
```

The exact elapsed time depends on `CNTFRQ_EL0` and is platform-specific.

---

# Timer Handler

File:

```text
application/timer_handler.cpp
```

```cpp
volatile unsigned long long g_timerTicks = 0;

void TimerHandler()
{
    ++g_timerTicks;
}
```

The volatile counter can be observed in a debugger or emulator to verify that timer interrupts are being dispatched.

---

# main.cpp

The application initializes the GIC, registers the timer handler, starts the timer, and waits in WFI:

```cpp
extern "C"
int main()
{
    GicDriver gic;

    GenericTimer timer;

    gic.Initialize();

    InterruptController::Instance().RegisterHandler(
        InterruptId::GenericTimerNonSecure,
        TimerHandler);

    timer.StartPeriodic(1000000U);

    while (true)
    {
        asm volatile("wfi");
    }

    return 0;
}
```

---

# Complete Interrupt Sequence

1. `_start` initializes the stack and installs `VBAR_EL1`.
2. `main()` initializes the GIC distributor and CPU interface.
3. `main()` registers `TimerHandler` for interrupt ID 30.
4. `main()` programs `CNTP_TVAL_EL0` and enables `CNTP_CTL_EL0`.
5. The timer PPI reaches the GIC distributor.
6. The GIC CPU interface raises IRQ to the Cortex-A53.
7. `VBAR_EL1` selects the Current EL with SPx IRQ vector.
8. `IrqCurrentEL_SPX` calls `ExceptionManager_HandleIrq()`.
9. The exception manager reads `GICC_IAR` through `GicDriver::AcknowledgeInterrupt()`.
10. The interrupt controller dispatches ID 30 to `TimerHandler()`.
11. `TimerHandler()` increments `g_timerTicks`.
12. The exception manager writes `GICC_EOIR` through `GicDriver::EndOfInterrupt()`.
13. `exception_entry.S` restores scratch registers and executes `eret`.

---

# Linker Script

File:

```text
startup/linker.ld
```

The linker script provides:

- The `_start` entry point
- Memory section layout
- The `.vectors` section
- The `__stack_top` stack symbol
- `.text`, `.rodata`, `.data`, and `.bss` sections

`_start` uses:

```asm
ldr x0, =__stack_top
mov sp, x0
```

---

# Configure the Project

From the project root:

```powershell
cmake -S . -B build -G Ninja -DCMAKE_TOOLCHAIN_FILE="toolchain-aarch64.cmake"
```

Expected result:

```text
Configuring done
Generating done
```

---

# Build the Project

```powershell
cmake --build build
```

Expected output:

```text
Linking CXX executable kernel.elf
```

Clean the build:

```powershell
cmake --build build --target clean
```

Perform a full clean:

```powershell
Remove-Item -Recurse -Force build
```

---

# Verify the ELF

Display section and segment sizes:

```powershell
aarch64-none-elf-size build\kernel.elf
```

Inspect symbols:

```powershell
aarch64-none-elf-nm build\kernel.elf
```

Expected symbols include:

```text
_start
main
vectors
IrqCurrentEL_SPX
ExceptionManager_HandleIrq
TimerHandler
g_timerTicks
GicDriver
GicDistributor
GicCpuInterface
InterruptController
GenericTimer
```

Verify the interrupt vector location:

```powershell
aarch64-none-elf-nm build\kernel.elf | findstr /i "vectors IrqCurrentEL_SPX"
```

---

# Debug Verification

The most important runtime check is whether `g_timerTicks` changes while the CPU is in the WFI loop.

Inspect in a debugger or emulator:

```text
g_timerTicks
GICC_IAR
GICC_EOIR
CNTP_CTL_EL0
CNTP_TVAL_EL0
GICD_CTLR
GICD_ISENABLER
```

Typical result:

```text
Before IRQ: g_timerTicks = 0
After IRQ:  g_timerTicks = 1
After repeated timer periods: g_timerTicks increases
```

If `g_timerTicks` does not increase:

1. Confirm that the toolchain is producing AArch64 code.
2. Confirm that `VBAR_EL1` contains `vectors`.
3. Confirm that `IrqCurrentEL_SPX` is reached.
4. Confirm that the GIC base addresses match the target platform.
5. Confirm that the distributor enables interrupt ID 30.
6. Confirm that the CPU interface priority mask and enable bits are configured.
7. Confirm that `CNTP_CTL_EL0` enables the timer.
8. Confirm that interrupt ID 30 is registered in `InterruptController`.

---

# Expected Warning

```text
kernel.elf has a LOAD segment with RWX permissions
```

Status:

```text
WARNING ONLY
```

This warning is acceptable for this learning phase. It will be addressed later with explicit memory attributes and an MMU configuration.

---

# Success Criteria

A successful build produces:

```text
build/

├── kernel.elf
├── build.ninja
└── CMakeCache.txt
```

The implementation is complete when:

```text
✅ startup.S initializes SP and installs VBAR_EL1
✅ vectors.S routes the Current EL IRQ vector
✅ exception_entry.S saves scratch registers and returns with ERET
✅ GicRegister definitions use the correct MMIO offsets
✅ GicDistributor initializes and enables interrupts
✅ GicCpuInterface initializes and handles IAR/EOIR
✅ GicDriver provides the interrupt abstraction
✅ InterruptController dispatches registered handlers
✅ GenericTimer programs CNTP_TVAL_EL0 and CNTP_CTL_EL0
✅ TimerHandler increments g_timerTicks
✅ Timer PPI 30 reaches the IRQ exception path
✅ kernel.elf builds successfully
```

---

# Platform Notes

- GICv2 addresses in `gic_registers.hpp` are educational placeholders for QEMU Virt.
- The target emulator or board may use different distributor and CPU-interface addresses.
- PPI routing and timer behavior may differ by exception level and security state.
- `GenericTimer` may need platform-specific initialization before it is used in a real boot environment.
- `main()` does not enable IRQ masks itself; interrupt routing must be verified through the CPU exception state and GIC configuration.

---

# Important Reality Check
At this point build success does NOT guarantee. For Real Interrupt Success we still need:

- Proper timer interrupt enable.
- Confirm timer PPI number for your platform.
- Enable the timer interrupt in the GIC.
- Proper context save/restore in exception_entry.S.

# Next Phase

Later phases can add:

- Full general-purpose register and exception-frame save/restore
- EL1 IRQ state setup
- Periodic timer rearming
- MMU and memory attributes
- UART output for runtime verification
- Additional interrupt sources
- Proper GICv2/v3 platform selection
- Interrupt-safe C++ code and stack management

