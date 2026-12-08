
import WebSocket from "ws";
import readline from "node:readline";

const serverUrl = process.argv[2] || process.env.WS_URL || "ws://127.0.0.1:8080";
const ws = new WebSocket(serverUrl);

const rl = readline.createInterface({
    input: process.stdin,
    output: process.stdout
});

let requestId = 1;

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
    rl.question("\nAction name (or exit): ", (action) => {
        action = action.trim();

        if (action.toLowerCase() === "exit") {
            ws.close();
            rl.close();
            return;
        }

        rl.question("Data (JSON): ", (input) => {
            try {
                const data = JSON.parse(input);
                if (data === null || typeof data !== "object" || Array.isArray(data)) {
                    throw new Error("Data must be a JSON object");
                }

                const request = {
                    id: requestId++,
                    action: action,
                    data: data
                };

                ws.send(JSON.stringify(request));
            } catch (error) {
                console.log("Invalid JSON input");
                ask();
            }
        });
    });
}
