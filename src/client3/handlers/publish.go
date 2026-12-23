package handlers

import (
	"client/client"
	"encoding/binary"
	"fmt"
)

func NewPublishHandler(cli *client.Client) Handler {
	return &publishHandler{
		cli: cli,
	}
}

type publishHandler struct {
	cli *client.Client
}

func (ph *publishHandler) Handle() bool {
	topic, ok := getTopic()
	if !ok {
		return false
	}
	fmt.Print("message: ")
	var pubMsg string
	if _, err := fmt.Scan(&pubMsg); err != nil {
		fmt.Println("failed to read payload")
		return false
	}
	payload := ph.newPayload(topic, pubMsg)
	message := newMessage('p', payload)
	return ph.cli.SendMessage(message)
}

func (ph *publishHandler) newPayload(topic, message string) []byte {
	payload := make([]byte, 4, 4+len(topic)+len(message))
	binary.BigEndian.PutUint32(payload, uint32(len(topic)))
	payload = append(payload, []byte(topic)...)
	payload = append(payload, []byte(message)...)
	return payload
}
