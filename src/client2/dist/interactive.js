import { createConnection } from "node:net";
import { argv } from "node:process";
async function main() {
    const port = Number(argv[2]);
    const socket = createConnection({
        host: "127.0.0.1",
        port: port,
    });
    socket.on("connect", () => {
        console.log("connected");
    });
}
main();
