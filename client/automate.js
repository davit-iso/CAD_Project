import { readFile } from "node:fs/promises";
import { resolve } from "node:path";
import { fileURLToPath } from "node:url";
import WebSocket from "ws";

const [requestsFile, serverUrlArg] = process.argv.slice(2);
const requestsPath = requestsFile
    ? resolve(requestsFile)
    : fileURLToPath(new URL("./requests.json", import.meta.url));
const serverUrl = serverUrlArg || process.env.WS_URL || "ws://127.0.0.1:8080";
const timeoutMs = 10_000;

function validateRequests(requests) {
    if (!Array.isArray(requests)) {
        throw new Error("Requests file must contain a JSON array");
    }

    requests.forEach((request, index) => {
        if (
            request === null ||
            typeof request !== "object" ||
            Array.isArray(request) ||
            typeof request.action !== "string" ||
            request.action.trim() === "" ||
            request.data === null ||
            typeof request.data !== "object" ||
            Array.isArray(request.data)
        ) {
            throw new Error(
                `Request at index ${index} must contain a non-empty action and an object-valued data field`
            );
        }
    });

    return requests;
}

function connect(ws) {
    return new Promise((resolve, reject) => {
        const timer = setTimeout(() => {
            ws.off("open", onOpen);
            ws.off("error", onError);
            reject(new Error(`Connection timed out after ${timeoutMs} ms`));
        }, timeoutMs);

        const onOpen = () => {
            clearTimeout(timer);
            ws.off("error", onError);
            resolve();
        };

        const onError = (error) => {
            clearTimeout(timer);
            ws.off("open", onOpen);
            reject(error);
        };

        ws.once("open", onOpen);
        ws.once("error", onError);
    });
}

function sendRequest(ws, request, id) {
    return new Promise((resolve, reject) => {
        const cleanup = () => {
            clearTimeout(timer);
            ws.off("message", onMessage);
            ws.off("error", onError);
        };

        const fail = (error) => {
            cleanup();
            reject(error);
        };

        const onMessage = (message) => {
            let response;
            try {
                response = JSON.parse(message.toString());
            } catch (error) {
                fail(new Error(`Server returned invalid JSON: ${error.message}`));
                return;
            }

            if (
                response === null ||
                typeof response !== "object" ||
                Array.isArray(response)
            ) {
                fail(new Error("Server response must be a JSON object"));
                return;
            }

            if (response.id !== id) {
                fail(new Error(`Expected response id ${id}, received ${response.id}`));
                return;
            }

            cleanup();
            resolve(response);
        };

        const onError = (error) => fail(error);
        const timer = setTimeout(
            () => fail(new Error(`Request ${id} timed out after ${timeoutMs} ms`)),
            timeoutMs
        );

        ws.once("message", onMessage);
        ws.once("error", onError);
        ws.send(JSON.stringify({ ...request, id }), (error) => {
            if (error) {
                fail(error);
            }
        });
    });
}

async function main() {
    const fileContents = await readFile(requestsPath, "utf8");
    const requests = validateRequests(JSON.parse(fileContents));
    const ws = new WebSocket(serverUrl);

    try {
        await connect(ws);
        console.log(`Connected to ${serverUrl}; sending ${requests.length} request(s)`);

        for (const [index, request] of requests.entries()) {
            const id = index + 1;
            const response = await sendRequest(ws, request, id);
            console.log(`\nResponse ${id}:`);
            console.log(JSON.stringify(response, null, 4));

            if (response.success !== true) {
                process.exitCode = 1;
            }
        }
    } finally {
        if (ws.readyState === WebSocket.OPEN) {
            ws.close();
        }
    }
}

main().catch((error) => {
    console.error(`Automation failed: ${error.message}`);
    process.exitCode = 1;
});
