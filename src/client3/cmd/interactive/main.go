package main

import (
	"client/client"
	"client/handlers"
	"fmt"
	"log"
	"os"
	"strconv"
)

func main() {
	port, err := strconv.Atoi(os.Args[1])
	if err != nil {
		log.Fatalln("invalid port")
	}
	var cli client.Client
	cli.Connect(port)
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
			handler := handlers.NewCreateHandler(&cli)
			if ok := handler.Handle(); !ok {
				continue loop
			}
		case 'p':
			handler := handlers.NewPublishHandler(&cli)
			if ok := handler.Handle(); !ok {
				continue loop
			}
		case 's':
			handler := handlers.NewSubscribeHandler(&cli)
			if ok := handler.Handle(); !ok {
				continue loop
			}
		case 'x':
			cli.Close()
			break loop
		default:
			fmt.Println("unknown type")
			continue loop
		}
	}
}
