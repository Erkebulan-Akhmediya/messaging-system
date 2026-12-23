package handlers

import "client/client"

func NewCreateHandler(cli *client.Client) Handler {
	return &createHandler{
		cli: cli,
	}
}

type createHandler struct {
	cli *client.Client
}

func (ch *createHandler) Handle() bool {
	topic, ok := getTopic()
	if !ok {
		return false
	}
	payload := ch.newPayload(topic)
	message := newMessage('c', payload)
	return ch.cli.SendMessage(message)
}

func (ch *createHandler) newPayload(topic string) []byte {
	return []byte(topic)
}
