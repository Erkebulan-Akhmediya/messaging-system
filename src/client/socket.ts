export async function createSocket(
    port: number,
    handler: (socket: Bun.Socket, data: Buffer) => void,
): Promise<Bun.Socket> {
    return await Bun.connect({
        hostname: "127.0.0.1",
        port: port,
        socket: {
            open(socket) {
                console.log("connected");
            },
            data: handler,
            close(socket) {
                console.log("closed");
            },
            error(socket, err) {
                console.error(err);
            },
        },
    });
}
