package handlers

import (
	"encoding/binary"
	"fmt"
)

type Handler interface {
	Handle() bool
}

func getTopic() (string, bool) {
	fmt.Print("topic: ")
	var topic string
	if _, err := fmt.Scan(&topic); err != nil {
		fmt.Println("failed to read a topic")
		return "", false
	}
	return topic, true
}

func newMessage(msgType byte, payload []byte) []byte {
	message := make([]byte, 4, 4+1+len(payload))
	binary.BigEndian.PutUint32(message, uint32(len(payload)))
	message = append(message, msgType)
	message = append(message, payload...)
	return message
}
