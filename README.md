A complete collection of TCP, UDP, and Packet Capture (PCAP) networking programs implemented in C.
This repository is designed for learners who want to understand how low-level network communication works with clean and practical examples.

🚀 Features
✅ TCP Programming

TCP Server

TCP Client

Multi-client communication

Calculator-based TCP server

Simple chat application

Select-based handling

✅ UDP Programming

UDP Server

UDP Client

Datagram messaging

Broadcast examples

✅ PCAP (Packet Capture)

Capture live packets

Apply filters

Print headers (Ethernet, IP, TCP, UDP)

Interface listing and selection

📂 Project Structure
Implementation-of-Socket-Programming/
│
├── TCP/
│   ├── tcp_server.c
│   ├── tcp_client.c
│   ├── select_server.c
│   ├── calc_server.c
│   └── ...
│
├── UDP/
│   ├── udp_server.c
│   ├── udp_client.c
│   └── ...
│
├── pcap1/
│   ├── pcap_capture.c
│   ├── pcap_filter.c
│   └── ...
│
└── README.md

🛠️ Technologies Used

C programming language

Socket API

bind(), listen(), accept(), connect(), send(), recv()

sendto(), recvfrom() for UDP

libpcap for packet analysis

🧠 Concepts Covered
🔹 Transport Layer

TCP (connection-oriented)

UDP (connectionless)

🔹 System Calls

Creating sockets

Binding addresses

Data transmission

Multiplexing with select()

🔹 Packet Sniffing

Capturing raw packets

Decoding headers

Filtering packets (BPF)

▶️ How to Run
Compile TCP
gcc tcp_server.c -o tcp_server
gcc tcp_client.c -o tcp_client

Run TCP
./tcp_server
./tcp_client

Compile UDP
gcc udp_server.c -o udp_server
gcc udp_client.c -o udp_client

Run UDP
./udp_server
./udp_client

Compile PCAP
gcc pcap_capture.c -o pcap_capture -lpcap

📸 Example Output
Server listening on port 8080...
Client connected.
Message received from client.
Sending response...

🎯 Purpose of This Repository

Make socket programming simple and beginner-friendly

Provide real working C programs

Help students preparing for OS, CN, or system programming labs

Give a practical understanding of networking concepts

🤝 Contributing

Pull requests are welcome!
You can contribute additional examples, bug fixes, or improved documentation.

⭐ Support

If you found this helpful, consider giving the repository a star ⭐ on GitHub!
