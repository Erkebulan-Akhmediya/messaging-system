async function main() {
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
    buf.write("a", 4);
    buf.write(payload, 5);
    socket.write(buf);
}

main();
