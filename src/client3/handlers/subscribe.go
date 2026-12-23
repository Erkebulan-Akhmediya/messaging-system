package handlers

import (
	"client/client"
)

func NewSubscribeHandler(cli *client.Client) Handler {
	return &subscribeHandler{
		cli: cli,
	}
}

type subscribeHandler struct {
	cli *client.Client
}

func (sh *subscribeHandler) Handle() bool {
	topic, ok := getTopic()
	if !ok {
		return false
	}
	payload := sh.newPayload(topic)
	message := newMessage('s', payload)
	if ok := sh.cli.SendMessage(message); !ok {
		return false
	}
	return true
}

func (sh *subscribeHandler) newPayload(topic string) []byte {
	return []byte(topic)
}
