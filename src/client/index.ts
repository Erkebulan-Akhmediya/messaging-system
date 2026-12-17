type Config = {
    port: number; // --port
    clients: number; // --clients
    requests: number; // --requests
};

const requestTimes = new Map<string, number>();

async function main() {
    const config = initConfig();
    const clients: Promise<void>[] = [];
    for (let i = 0; i < config.clients; i++) {
        clients.push(emulateClient(i, config.port, config.requests));
    }
    await Promise.all(clients);
    const requestTimesJSON = JSON.stringify(
        Object.fromEntries(requestTimes),
        null,
        2,
    );
    Bun.write("./request_times.json", requestTimesJSON);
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
    for (let i = 0; i < requests; i++) {
        const requestId = Bun.randomUUIDv7();
        const message = createMessage(clientId, requestId);
        const departureTime = performance.now();
        socket.write(message);
        requestTimes.set(requestId, departureTime);
        await Bun.sleep(Math.random() * 2000);
    }
    socket.close();
}

async function prepareResult() {
    type Request = {
        id: string;
        time: number;
    };
    const requests: Request[] = [];
    for (const [id, time] of requestTimes) {
        requests.push({ id, time });
    }
    requests.sort((a, b) => a.time * 1000 - b.time * 1000);

    await Bun.write("./request_times.json", JSON.stringify(requests));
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
                const arrivalTime = performance.now();
                const message = data.toString();
                const time = arrivalTime - requestTimes.get(message);
                requestTimes.set(message, time);
                console.log("received:", message);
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

function createMessage(clientId: number, requestId: string): Buffer {
    const payload = requestId;
    const buf = Buffer.alloc(4 + 1 + payload.length);
    buf.writeInt32BE(payload.length);
    buf.write(String.fromCharCode(33 + clientId), 4);
    buf.write(payload, 5);
    return buf;
}

main();
