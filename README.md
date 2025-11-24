📘 Embedded Event Logger (C)

A lightweight Event Logging System implemented in pure C, inspired by real embedded systems.
It records system events with timestamps, event types, numeric values, and optional messages.
Events are stored in a Ring Buffer (Circular Buffer) and can be printed, saved to a binary file, or loaded back.


----------------------------------------------------------------------------------------------------------------------------


🚀 Features
✔ Ring Buffer (Circular Log Storage)

Efficient circular buffer with automatic overwrite of the oldest entries when full.

✔ Timestamped Events

Every event includes a relative timestamp (ms since system start), similar to RTOS logs.

✔ Event Types (Enum-Based)

Includes events such as:

INIT

SENSOR_READ

LED_TOGGLE

TASK_DONE

WARNING

ERROR

Easy to extend with new event categories.

✔ Binary Save / Load

Events can be stored to a .bin file and restored later for debugging.

✔ Human-Readable Log Printing

Formatted output that shows events from oldest to newest.




----------------------------------------------------------------------------------------------------------------------------




📂 File Included
event_logger.c


This single file contains the entire implementation:

Event struct

Enum type system

Ring buffer

Logging API

Save/Load API

Demo in main()




----------------------------------------------------------------------------------------------------------------------------


🧠 How It Works
1) Create an Event
log_event(&logger, EVT_SENSOR_READ, 450, "Temp sensor");

2) Events are stored in a Circular Buffer

head moves forward

If buffer is full → oldest event is overwritten

3) Print the logs
print_logs(&logger);

4) Save to binary:
save_logs(&logger, "events.bin");

5) Load back:
load_logs(&logger, "events.bin");




----------------------------------------------------------------------------------------------------------------------------



🧪 Example Output
=== Embedded Event Logger (C) ===

=== EVENT LOGS (6 events) ===
[ 0 ms] INIT          value=1 msg=System boot
[ 1 ms] SENSOR_READ   value=450 msg=Temp sensor
[ 1 ms] LED_TOGGLE    value=1 msg=LED ON
[ 1 ms] TASK_DONE     value=0 msg=ReadSensor task done
[ 1 ms] WARNING       value=2 msg=High temp warning
[ 1 ms] ERROR         value=3 msg=Sensor disconnected
================================

Logs saved to events.bin
Logs loaded from events.bin


----------------------------------------------------------------------------------------------------------------------------

💡 Why This Project Is Valuable?

This project demonstrates strong knowledge of:

Memory management

Structs and enums

Circular buffers

System-level time handling

Binary file serialization

Debug logging techniques used in embedded devices

Clean API design

These skills are essential for:

Embedded Firmware Engineering

C/C++ Development

Systems Programming

IoT / Automotive / RTOS work




----------------------------------------------------------------------------------------------------------------------------



🛠 How to Compile
Windows (MinGW)
gcc event_logger.c -o logger.exe
logger.exe

Linux / macOS
gcc event_logger.c -o logger
./logger
