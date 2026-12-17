
import WebSocket from "ws";
import readline from "node:readline";

const serverUrl = process.argv[2] || process.env.WS_URL || "ws://127.0.0.1:8080";
const ws = new WebSocket(serverUrl);

const rl = readline.createInterface({
    input: process.stdin,
    output: process.stdout
});

ws.on("open", () => {
    console.log(`Connected to C++ server at ${serverUrl}`);

    ask();
});

ws.on("message", (message) => {
    try {
        const response = JSON.parse(message.toString());

        console.log("\nServer response:");
        console.log(JSON.stringify(response, null, 4));

        ask();
    } catch (error) {
        console.error("Invalid server response");
        ask();
    }
});

ws.on("error", (error) => {
    console.error("Connection error:", error.message);
});

ws.on("close", () => {
    console.log("Connection closed");
    rl.close();
});

function ask() {
    rl.question("\nRequest (JSON array, or exit): ", (input) => {
        input = input.trim();

        if (input.toLowerCase() === "exit") {
            ws.close();
            rl.close();
            return;
        }

        try {
            const request = JSON.parse(input);
            if (!Array.isArray(request)) {
                throw new Error("Request must be a JSON array");
            }

            ws.send(JSON.stringify(request));
        } catch (error) {
            console.log(`Invalid request: ${error.message}`);
            ask();
        }
    });
}
