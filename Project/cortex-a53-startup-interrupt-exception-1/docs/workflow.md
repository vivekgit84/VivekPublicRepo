```plantuml
@startuml

title Cortex-A53 Bare-Metal Boot and Timer Interrupt Path

skinparam sequence {
    ArrowColor #44546A
    ActorBorderColor #44546A
    ParticipantBorderColor #44546A
    ParticipantBackgroundColor #EAF2F8
    LifeLineBorderColor #7F8C8D
}

actor Reset

participant "_start\nstartup.S" as START
participant "vectors\nvectors.S" as VECTOR
participant "VBAR_EL1" as VBAR
participant "main()" as MAIN

participant "GicDriver" as GIC
participant "GicDistributor\nGICD" as GICD
participant "GicCpuInterface\nGICC" as GICC

participant "InterruptController" as IC
participant "GenericTimer\nCNTP_EL0" as TIMER
participant "ExceptionManager\nexception_manager.cpp" as EM
participant "exception_entry.S" as ENTRY
participant "TimerHandler" as ISR

== Reset and boot ==

Reset -> START : reset vector
activate START

START -> START : set SP = __stack_top
START -> VBAR : write vectors address
VBAR -> VBAR : isb
START -> MAIN : bl main()
deactivate START

activate MAIN

== Initialization ==

MAIN -> GIC : gic.Initialize()
activate GIC

GIC -> GICD : Initialize()
activate GICD
GICD -> GICD : write GICD_CTLR = 1
GICD --> GIC : distributor enabled
deactivate GICD

GIC -> GICC : Initialize()
activate GICC
GICC -> GICC : set GICC_PMR
GICC -> GICC : set GICC_BPR
GICC -> GICC : write GICC_CTLR = 1
GICC --> GIC : CPU interface enabled
deactivate GICC

GIC --> MAIN : initialization complete
deactivate GIC

MAIN -> IC : RegisterHandler(ID 30, TimerHandler)
MAIN -> TIMER : StartPeriodic(1000000)
activate TIMER
TIMER -> TIMER : write CNTP_TVAL_EL0
TIMER -> TIMER : write CNTP_CTL_EL0 enable bit
TIMER --> MAIN : timer enabled
deactivate TIMER

MAIN -> MAIN : wfi loop

== Interrupt event ==

TIMER -> GICD : interrupt ID 30 becomes pending
activate GICD
GICD -> GICC : forward pending interrupt
deactivate GICD

activate GICC
GICC -> VBAR : assert IRQ
deactivate GICC

VBAR -> VECTOR : branch to Current EL with SPx IRQ vector
activate VECTOR

VECTOR -> ENTRY : IrqCurrentEL_SPX
activate ENTRY
ENTRY -> ENTRY : stp x0, x1, [sp, #-16]!

ENTRY -> EM : ExceptionManager_HandleIrq()
activate EM

EM -> GIC : AcknowledgeInterrupt()
activate GIC
GIC -> GICC : read GICC_IAR
activate GICC
GICC --> GIC : interrupt ID 30
deactivate GICC
GIC --> EM : 30
deactivate GIC

EM -> IC : Dispatch(30)
activate IC
IC -> ISR : TimerHandler()
activate ISR
ISR -> ISR : g_timerTicks++
ISR --> IC : return
deactivate ISR
IC --> EM : handler complete
deactivate IC

EM -> GIC : EndOfInterrupt(30)
activate GIC
GIC -> GICC : write GICC_EOIR
activate GICC
GICC --> GIC : complete
deactivate GICC
GIC --> EM : complete
deactivate GIC

EM --> ENTRY : return
deactivate EM

ENTRY -> ENTRY : ldp x0, x1, [sp], #16
ENTRY -> ENTRY : eret
deactivate ENTRY
deactivate VECTOR

MAIN <- MAIN : resume WFI

@enduml
```
