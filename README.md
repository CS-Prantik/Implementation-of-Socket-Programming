# 🌐 Implementation of Socket Programming

![Stars](https://img.shields.io/github/stars/CS-Prantik/Implementation-of-Socket-Programming?style=for-the-badge)
![Forks](https://img.shields.io/github/forks/CS-Prantik/Implementation-of-Socket-Programming?style=for-the-badge)
![Issues](https://img.shields.io/github/issues/CS-Prantik/Implementation-of-Socket-Programming?style=for-the-badge)
![Language](https://img.shields.io/badge/Language-C-blue?style=for-the-badge)
![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20Windows-green?style=for-the-badge)
![Type](https://img.shields.io/badge/Category-Networking-yellow?style=for-the-badge)

A clean and structured collection of **TCP**, **UDP**, and **PCAP** networking programs written in **C**.  
This repository is designed for system programmers, students, and networking beginners who want to understand socket-level communication.

---

## 📁 Project Structure

| 📁 Directory / File        | 📌 Description                           |
|----------------------------|-------------------------------------------|
| **TCP/**                   | TCP-based socket programs                 |
| ├── tcp_server.c          | 🖥️  Basic TCP server implementation        |
| ├── tcp_client.c          | 💬 TCP client implementation               |
| ├── calc_server.c         | 🧮 Calculator server (TCP)                 |
| └── select_server.c       | 🔀 Multi-client server using select()      |
|                            |                                           |
| **UDP/**                   | UDP-based socket programs                 |
| ├── udp_server.c          | 📡 UDP server implementation               |
| └── udp_client.c          | 📩 UDP client implementation               |
|                            |                                           |
| **pcap1/**                 | Packet capture (PCAP) programs            |
| ├── pcap_capture.c        | 🎯 Capture and display packets             |
| └── pcap_filter.c         | 🧪 Filter and parse packets (libpcap)      |
|                            |                                           |
| **README.md**             | 📘 Project documentation                   |



---

## 🚀 Features

### 🔵 TCP (Transmission Control Protocol)
- ✔️ Basic TCP client–server communication  
- ✔️ Multi-client server using `select()`  
- ✔️ Calculator server logic  
- ✔️ Chat-like message handling  

### 🟢 UDP (User Datagram Protocol)
- ✔️ Connectionless communication  
- ✔️ Simple client–server examples  
- ✔️ Lightweight datagram sending  

### 🟣 PCAP (Packet Capture)
- ✔️ Capture live packets  
- ✔️ Read & decode headers  
- ✔️ Apply filters using BPF  
- ✔️ Print Ethernet / IP / TCP / UDP details  

---

## 🧠 Concepts Covered

- 🌍 Transport layer fundamentals  
- 🔌 Sockets (`AF_INET`, `SOCK_STREAM`, `SOCK_DGRAM`)  
- 📡 Data transfer (`send`, `recv`, `sendto`, `recvfrom`)  
- 🌐 Connection setup and teardown  
- 🔎 Packet sniffing using **libpcap**  
- 🧵 Multiplexing with `select()`  

---

## 🛠️ How to Compile & Run

### 🟦 TCP Programs
gcc tcp_server.c -o tcp_server
gcc tcp_client.c -o tcp_client

./tcp_server
./tcp_client


### 🟩 UDP Programs
gcc udp_server.c -o udp_server
gcc udp_client.c -o udp_client

./udp_server
./udp_client


### 🟪 PCAP Programs
gcc pcap_capture.c -o pcap_capture -lpcap
./pcap_capture


---

## 🎯 Purpose of This Repository

- Learn networking concepts with hands-on examples  
- Understand low-level socket communication  
- Practice for OS/Networking labs  
- Prepare for interviews involving C and networking  

---

## 🤝 Contributing

Pull requests are welcome.  
New socket examples, fixes, or improvements are appreciated.

---

## ⭐ Show Support

If this project helped you, consider giving it a **STAR** ⭐ on GitHub.

