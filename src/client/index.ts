async function main() {
    for (let i = 0; i < 10; i++) {
      await emulateClient(i)
  }
}

async function emulateClient(clientId: number) {
    const socket = await Bun.connect({
        hostname: "127.0.0.1",
        port: Number(Bun.argv[2]),
        socket: {
            open(socket) {
                console.log("connected");
            },
            data(socket, data) {
                console.log("received:", data.toString());
            },
            close(socket) {
                console.log("closed");
            },
            error(socket, err) {
                console.error(err);
            },
        },
    });
    const payload = "test";
    const buf = Buffer.alloc(4 + 1 + payload.length);
    buf.writeInt32BE(payload.length);
    buf.write(String.fromCharCode('a'.charCodeAt(0) + clientId), 4);
    buf.write(payload, 5);
    setInterval(() => { socket.write(buf) }, 500);
}

main();
