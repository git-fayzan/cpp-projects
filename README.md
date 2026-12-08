# C++ TCP P2P Chat Application

A lightweight, console-based peer-to-peer (P2P) chat application built in C++ using Winsock (TCP). Designed exclusively for direct 1-on-1 communication between two clients on Windows.

## Key Features
* **Direct 1-on-1 Communication:** Strict peer-to-peer architecture supporting two clients (no group chats).
* **Slang Word Filtration:** Automatically detects and filters out inappropriate or slang words during messaging.
* **Message Timestamps:** Attaches exact date and time stamps to messages for accurate tracking.
* **Silent Data Logging:** Automatically saves chat logs to a local file in the background without printing or exposing saved history on the console screen.

## Requirements & Compilation
* **OS:** Windows
* **Compiler:** Microsoft Visual C++ (MSVC) / Visual Studio *(Required for `#pragma comment(lib, "ws2_32.lib")`)*

### How to Run
1. Download or clone this repository to your Windows machine.
2. Open the `.cpp` file(s) in **Visual Studio** (or compile via the **Developer Command Prompt for VS** using `cl main.cpp`).
3. Run the executable on both client machines to connect and start chatting.
