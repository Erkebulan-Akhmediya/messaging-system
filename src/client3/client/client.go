package client

import (
	"encoding/binary"
	"fmt"
	"log"
	"net"
)

type Client struct {
	conn net.Conn
}

func (c *Client) Connect(port int) {
	var err error
	c.conn, err = net.Dial("tcp", fmt.Sprintf("127.0.0.1:%d", port))
	if err != nil {
		log.Fatalln("failed to connect:", err)
	}
	go c.readMessages()
}

func (c *Client) readMessages() {
	for {
		var payloadLenBytes [4]byte
		_, _ = c.conn.Read(payloadLenBytes[:])
		payloadLen := binary.BigEndian.Uint32(payloadLenBytes[:])
		payload := make([]byte, 0, payloadLen)
		_, _ = c.conn.Read(payload)
		fmt.Println("incoming:", string(payload))
	}
}

func (c *Client) SendMessage(message []byte) bool {
	if _, err := c.conn.Write(message); err != nil {
		fmt.Println("failed to send a message")
		return false
	}
	return true
}

func (c *Client) Close() {
	if err := c.conn.Close(); err != nil {
		log.Println("failed to close connection:", err)
	}
}
