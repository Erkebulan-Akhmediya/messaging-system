import { createSocket } from "./socket";

async function main() {
    const port = Number(Bun.argv[2]);
    const socket = await createSocket(port, handler);

    let type: string | null = null;
    let payload: string | null = null;
    process.stdout.write("type: ");
    for await (const line of console) {
        if (!type) {
            type = line;
            const vaild_types = ["c", "p", "s", "x"];
            if (!vaild_types.includes(type)) {
                console.log("unsupported type");
                process.stdout.write("type: ");
                type = null;
                continue;
            }
            process.stdout.write("payload: ");
        } else {
            payload = line;
            const message = createMessage(type, payload);
            socket.write(message);
            type = null;
            payload = null;
            await Bun.sleep(1000);
            process.stdout.write("type: ");
        }
    }
}

function handler(socket: Bun.Socket, data: Buffer): void {
    console.log(`received: ${data.toString()}`);
}

function createMessage(type: string, payload: string): Buffer {
    const buf = Buffer.alloc(4 + 1 + payload.length);
    buf.writeInt32BE(payload.length, 0);
    buf.write(type[0], 4);
    buf.write(payload, 5);
    return buf;
}

main();
