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
			continue loop
		}
		switch msgType[0] {
		case 'c':
			fmt.Print("topic: ")
			var topic string
			if _, err := fmt.Scan(&topic); err != nil {
				fmt.Println("failed to read topic")
				continue loop
			}
			message := make([]byte, 4, 4+1+len(topic))
			binary.BigEndian.PutUint32(message, uint32(len(topic)))
			message = append(message, 'c')
			message = append(message, []byte(topic)...)
			if _, err := conn.Write(message); err != nil {
				fmt.Println("failed to send a message")
				continue loop
			}
		case 'x':
			conn.Close()
			break loop
		default:
			fmt.Println("unknown type")
			continue loop
		}
	}
}
