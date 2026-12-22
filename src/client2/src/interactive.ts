import { createConnection } from "node:net";
import { argv } from "node:process";
import { createInterface } from "node:readline";

async function main() {
    const port = Number(argv[2]);
    const socket = createConnection({
        host: "127.0.0.1",
        port: port,
    });
    socket.on("connect", () => {
        console.log("connected");
    });
    createInterface({
        input: process.stdin,
    });
}

main();
