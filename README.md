# Trivial File Transfer Protocol (TFTP)

## Overview

This project implements a **Trivial File Transfer Protocol (TFTP)** client-server application in **C** using **UDP sockets** on Linux. The application supports reliable file transfer through packet acknowledgments, retransmissions, and multiple transfer modes.

## Features

* Upload files from Client to Server (**WRQ – Write Request**)
* Download files from Server to Client (**RRQ – Read Request**)
* UDP-based communication
* Packet acknowledgment (ACK) mechanism
* Packet numbering for reliable data transfer
* Retransmission support for lost packets
* Multiple transfer modes:

  * Default
  * Octet (Binary)
  * NetASCII (Text)
* NetASCII to Local and Local to NetASCII conversion
* Command-line menu interface

## Technologies Used

* C Programming
* Linux
* UDP Socket Programming
* POSIX System Calls
* File Handling
* GCC Compiler

## Project Structure

```
├── client.c          # Client application
├── client_transfer.c # Client file transfer functions
├── server.c          # Server application
├── server_transfer.c # Server file transfer functions
├── client.h
├── server.h
├── Makefile
└── README.md
```

## Working

### Client

* Connects to the TFTP server.
* Sends Read Request (RRQ) or Write Request (WRQ).
* Transfers files in selected mode.
* Waits for acknowledgments after each packet.

### Server

* Listens for client requests on UDP port **6969**.
* Handles upload and download requests.
* Verifies packet sequence.
* Sends acknowledgments for every received packet.

## Transfer Modes

| Mode     | Description                                            |
| -------- | ------------------------------------------------------ |
| Default  | Transfers data in 512-byte packets                     |
| Octet    | Binary transfer (1-byte chunks in this implementation) |
| NetASCII | Converts text between Local format and NetASCII format |

## Reliability Mechanism

* Packet numbering
* ACK-based communication
* Retransmission on missing ACK
* End-of-file detection using zero-byte packet

## How to Build

Compile the server:

```bash
gcc server.c server_transfer.c -o server
```

Compile the client:

```bash
gcc client.c client_transfer.c -o client
```

Or use the provided Makefile:

```bash
make
```

## Running the Project

Start the server:

```bash
./server
```

Run the client:

```bash
./client
```

Client Menu:

```
1. Connect
2. Put
3. Get
4. Mode
5. Exit
```

## Example Workflow

1. Start the server.
2. Run the client.
3. Connect to the server using IP address and port.
4. Select the transfer mode.
5. Upload or download a file.
6. Wait for transfer completion.

## Learning Outcomes

* UDP Socket Programming
* Client-Server Architecture
* POSIX System Calls
* Reliable Data Transfer
* File Handling in C
* Packet-based Communication
* NetASCII Encoding/Decoding

## Future Enhancements

* Timeout using `select()` or `poll()`
* Concurrent client handling
* Error packet implementation
* CRC/Checksum validation
* Progress indicator
* Command-line arguments instead of menu
* Logging support

## Author

**Vamsi**
