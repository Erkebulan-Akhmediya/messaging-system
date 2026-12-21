import { createSocket } from "./socket";

enum Type {
    CreateTopic,
    Publish,
    Subscibe,
    Unsubscribe,
    Close,
}

async function main() {
    const port = Number(Bun.argv[2]);
    const socket = await createSocket(port, handler);

    // this is some kind of a state machine
    // seems like it is possible to refactor this in a beautiful way
    // but I haven't yet figured it out
    let type: Type | null = null;
    let topic: string | null = null;
    let payload: string | null = null;
    process.stdout.write("type: ");
    for await (const line of console) {
        if (!type) {
            switch (line[0]) {
                case "c":
                    type = Type.CreateTopic;
                    process.stdout.write("topic: ");
                    break;
                case "p":
                    type = Type.Publish;
                    process.stdout.write("topic: ");
                    break;
                case "s":
                    type = Type.Subscibe;
                    process.stdout.write("topic: ");
                    break;
                case "u":
                    type = Type.Unsubscribe;
                    process.stdout.write("topic: ");
                    break;
                case "x":
                    type = Type.Close;
                    socket.write("x");
                    socket.close();
                    return;
                default:
                    console.log("unsupported type");
                    process.stdout.write("type: ");
                    type = null;
                    payload = null;
                    payload = null;
                    await Bun.sleep(1000);
                    process.stdout.write("type: ");
            }
        } else if (!topic) {
            topic = line;
            switch (type.valueOf()) {
                case Type.CreateTopic.valueOf():
                    const cMessage = createMessage("c", topic);
                    socket.write(cMessage);
                    type = null;
                    payload = null;
                    payload = null;
                    await Bun.sleep(1000);
                    process.stdout.write("type: ");
                    break;
                case Type.Publish.valueOf():
                    process.stdout.write("payload: ");
                    break;
                case Type.Subscibe.valueOf():
                    const sMessage = createMessage("s", topic);
                    socket.write(sMessage);
                    type = null;
                    payload = null;
                    payload = null;
                    await Bun.sleep(1000);
                    process.stdout.write("type: ");
                    break;
                case Type.Unsubscribe.valueOf():
                    const uMessage = createMessage("u", topic);
                    socket.write(uMessage);
                    type = null;
                    payload = null;
                    payload = null;
                    await Bun.sleep(1000);
                    process.stdout.write("type: ");
                    break;
            }
        } else if (!payload) {
            payload = line;
            const pMessage = createMessage("p", payload);
            socket.write(pMessage);
            type = null;
            payload = null;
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
