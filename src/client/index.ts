type Config = {
    port: number; // --port
    clients: number; // --clients
    requests: number; // --requests
};

async function main() {
    const config = initConfig();
    const clients: Promise<void>[] = [];
    for (let i = 0; i < config.clients; i++) {
        clients.push(emulateClient(i, config.port, config.requests));
    }
    await Promise.all(clients);
}

function initConfig(): Config {
    const config: Config = {
        port: 0,
        requests: 0,
        clients: 0,
    };
    for (let i = 2; i < Bun.argv.length; i++) {
        switch (Bun.argv[i]) {
            case "--port":
                config.port = Number(Bun.argv[i + 1]);
                i++;
                break;
            case "--requests":
                config.requests = Number(Bun.argv[i + 1]);
                i++;
                break;
            case "--clients":
                config.clients = Number(Bun.argv[i + 1]);
                i++;
                break;
        }
    }
    return config;
}

async function emulateClient(
    clientId: number,
    port: number,
    requests: number,
): Promise<void> {
    const socket = await createSocket(port);
    const message = createMessage(clientId);
    for (let i = 0; i < requests; i++) {
        socket.write(message);
        await Bun.sleep(Math.random() * 2000);
    }
    socket.close();
}

async function createSocket(port: number): Promise<Bun.Socket> {
    return await Bun.connect({
        hostname: "127.0.0.1",
        port: port,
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
}

function createMessage(clientId: number): Buffer {
    const payload = "test";
    const buf = Buffer.alloc(4 + 1 + payload.length);
    buf.writeInt32BE(payload.length);
    buf.write(String.fromCharCode("a".charCodeAt(0) + clientId)[0], 4);
    buf.write(payload, 5);
    return buf;
}

main();
