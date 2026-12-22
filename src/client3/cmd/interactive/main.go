package main

import (
	"encoding/binary"
	"fmt"
	"log"
	"net"
)

func main() {
	conn, err := net.Dial("tcp", "127.0.0.1:8080")
	if err != nil {
		log.Fatalln("failed to connect:", err)
	}
loop:
	for {
		fmt.Print("type: ")
		var msgType string
		if _, err := fmt.Scanln(&msgType); err != nil {
			fmt.Println("failed to read type")
			continue
		}
		switch msgType[0] {
		case 'c':
			fmt.Print("topic: ")
			var topic string
			if _, err := fmt.Scan(&topic); err != nil {
				fmt.Println("failed to read topic")
				continue
			}
			payloadLen := make([]byte, 4)
			binary.BigEndian.PutUint32(payloadLen, uint32(len(topic)))
			if _, err := conn.Write(payloadLen); err != nil {
				fmt.Println("failed to send payload length")
				continue
			}
			if _, err := conn.Write([]byte(topic)); err != nil {
				fmt.Println("failed to send topic")
				continue
			}
		case 'x':
			conn.Close()
			break loop
		default:
			fmt.Println("unknown type")
			continue
		}
	}
}
