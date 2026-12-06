# CN Lab – easy C++ codes (Windows)

Compile: `g++ X.cpp -o X.exe`  (add `-lws2_32` if the file uses winsock)
Socket programs: start the **server/receiver first**, then the client/sender.
Same PC uses `127.0.0.1`. For two PCs, change it in the client to the server PC's IP (see `ipconfig`).

| No. | File(s) |
|----|----|
| 1 | `1.cpp` – all 6 line codes with graphs |
| 2a | `2a.cpp` – network commands |
| 2b | `2b_packet_tracer.txt` |
| 3 | `3.cpp` (Hamming) · Wireshark version: `3_server.cpp` + `3_client.cpp` (port 6003) |
| 4 | `4.cpp` (CRC) · Wireshark version: `4_server.cpp` + `4_client.cpp` (port 6004) |
| 5 | `5.cpp` (Stop & Wait) · Wireshark version: `5_receiver.cpp` + `5_sender.cpp` (port 6005) |
| 6 | `6.cpp` (Go-Back-N) · Wireshark version: `6_receiver.cpp` + `6_sender.cpp` (port 6006) |
| 7 | `7.cpp` (Selective Repeat) · Wireshark version: `7_receiver.cpp` + `7_sender.cpp` (port 6007) |
| 8 | `8_ospf.txt` |
| 9 | `9_rip.txt` |
| 10a | `10a_server.cpp` + `10a_client.cpp` (port 5001) |
| 10b | `10b_server.cpp` + `10b_client.cpp` (port 5002, sends `send.txt`) |
| 11a | `11a_server.cpp` + `11a_client.cpp` (port 5003) |
| 11b | `11b_server.cpp` + `11b_client.cpp` (port 5004) |
| 12 | `12_server.cpp` + `12_client.cpp` (port 5005) – 12a with .mp3, 12b with .mp4 |
| 13 | `13_receiver.cpp` + `13_sender.cpp` (UDP, port 5006) |
| 14 | `14_wireshark_analysis.txt` |
| 15 | `15.cpp` + `15_packet_tracer.txt` |
| 16 | `16.cpp` – DNS lookup |
| 17 | `17.cpp` – reads a Wireshark `.pcap` file |
| 18 | `18_server.cpp` + `18_client.cpp` (TCP chat, port 5007) |
| 19 | `19.cpp` (UDP chat, run twice) |

Wireshark filter examples: `tcp.port == 5001`, `udp.port == 5006`
