import assert from "node:assert/strict";
import { spawn } from "node:child_process";
import { readFile } from "node:fs/promises";
import net from "node:net";
import { dirname, resolve } from "node:path";
import WebSocket from "ws";

const [serverPath, scenariosPath] = process.argv.slice(2);
if (!serverPath || !scenariosPath) {
    throw new Error("Usage: node integration_test.js <server-path> <scenarios-file>");
}

const startupTimeoutMs = 10_000;
const requestTimeoutMs = 5_000;

function delay(ms) {
    return new Promise((resolve) => setTimeout(resolve, ms));
}

async function getFreePort() {
    const probe = net.createServer();
    await new Promise((resolve, reject) => {
        probe.once("error", reject);
        probe.listen(0, "127.0.0.1", resolve);
    });
    const { port } = probe.address();
    await new Promise((resolve, reject) => probe.close((error) => error ? reject(error) : resolve()));
    return port;
}

function connectOnce(url) {
    return new Promise((resolve, reject) => {
        const socket = new WebSocket(url);
        const onError = (error) => {
            socket.removeAllListeners("open");
            reject(error);
        };
        socket.once("open", () => {
            socket.removeListener("error", onError);
            resolve(socket);
        });
        socket.once("error", onError);
    });
}

async function connectWithRetry(url, server) {
    const deadline = Date.now() + startupTimeoutMs;
    let lastError;
    while (Date.now() < deadline) {
        if (server.exitCode !== null) {
            throw new Error(`Server exited during startup with code ${server.exitCode}`);
        }
        try {
            return await connectOnce(url);
        } catch (error) {
            lastError = error;
            await delay(100);
        }
    }
    throw new Error(`Could not connect to test server: ${lastError?.message ?? "timeout"}`);
}

function sendRequest(socket, request, requestNumber) {
    return new Promise((resolve, reject) => {
        const cleanup = () => {
            clearTimeout(timer);
            socket.removeListener("message", onMessage);
            socket.removeListener("error", onError);
        };
        const onError = (error) => {
            cleanup();
            reject(error);
        };
        const onMessage = (message) => {
            cleanup();
            try {
                resolve(JSON.parse(message.toString()));
            } catch (error) {
                reject(new Error(`Response ${requestNumber} was not valid JSON: ${error.message}`));
            }
        };
        const timer = setTimeout(() => {
            cleanup();
            reject(new Error(`Request ${requestNumber} timed out`));
        }, requestTimeoutMs);

        socket.once("message", onMessage);
        socket.once("error", onError);
        socket.send(JSON.stringify(request), (error) => {
            if (error) onError(error);
        });
    });
}

async function main() {
    const scenarios = JSON.parse(await readFile(scenariosPath, "utf8"));
    assert(Array.isArray(scenarios) && scenarios.length > 0,
        "Scenario file must contain at least one scenario");

    for (const [scenarioIndex, scenario] of scenarios.entries()) {
        assert(typeof scenario.name === "string",
            `Scenario ${scenarioIndex + 1} must have a name`);
        const steps = scenario.requestsFile
            ? JSON.parse(await readFile(resolve(dirname(scenariosPath), scenario.requestsFile), "utf8"))
                .map((request) => ({ request }))
            : scenario.steps;
        assert(Array.isArray(steps) && steps.length > 0,
            `Scenario ${scenario.name} must contain requests or non-empty steps`);

        // A new server process gives every scenario a fresh Manager and no prior planes or objects.
        const port = await getFreePort();
        const server = spawn(serverPath, [String(port)], { stdio: ["ignore", "ignore", "pipe"] });
        let serverErrors = "";
        server.stderr.setEncoding("utf8");
        server.stderr.on("data", (chunk) => { serverErrors += chunk; });

        let socket;
        const captures = {};
        try {
            socket = await connectWithRetry(`ws://127.0.0.1:${port}`, server);
            let successfulResponses = 0;
            let rejectedResponses = 0;
            for (const [stepIndex, step] of steps.entries()) {
                const request = resolveReferences(step.request, captures);
                const response = await sendRequest(socket, request, stepIndex + 1);
                assert(response && typeof response === "object" && !Array.isArray(response),
                    `${scenario.name}, step ${stepIndex + 1}: response must be an object`);
                if (step.success !== undefined) {
                    assert.equal(response.success, step.success,
                        `${scenario.name}, step ${stepIndex + 1}: unexpected success value; ${JSON.stringify(response)}`);
                }

                if (step.resultContains) {
                    assert(response.success,
                        `${scenario.name}, step ${stepIndex + 1}: cannot check result fields on a failed response`);
                    assertSubset(response.result, resolveReferences(step.resultContains, captures),
                        `${scenario.name}, step ${stepIndex + 1} result`);
                }
                if (step.resultEquals !== undefined) {
                    assert(response.success,
                        `${scenario.name}, step ${stepIndex + 1}: cannot check result on a failed response`);
                    assert.deepEqual(response.result, resolveReferences(step.resultEquals, captures),
                        `${scenario.name}, step ${stepIndex + 1}: unexpected result`);
                }

                if (response.success) {
                    successfulResponses += 1;
                } else {
                    rejectedResponses += 1;
                    assert.equal(typeof response.error, "string",
                        `${scenario.name}, step ${stepIndex + 1}: rejected response must include error text`);
                    if (step.errorContains) {
                        assert(response.error.includes(step.errorContains),
                            `${scenario.name}, step ${stepIndex + 1}: expected error containing ${JSON.stringify(step.errorContains)}, got ${JSON.stringify(response.error)}`);
                    }
                }

                if (step.capture) {
                    assert(Number.isInteger(response.result?.ID),
                        `${scenario.name}, step ${stepIndex + 1}: captured result must contain an integer ID`);
                    captures[step.capture] = response.result;
                }
                if (step.deletedRef) {
                    assert(response.result?.deleted?.includes(captures[step.deletedRef]?.ID),
                        `${scenario.name}, step ${stepIndex + 1}: expected captured object to be deleted`);
                }
            }
            console.log(`Integration scenario passed: ${scenario.name} (${steps.length} requests: ${successfulResponses} successful, ${rejectedResponses} rejected).`);
        } catch (error) {
            const detail = serverErrors.trim();
            throw new Error(detail
                ? `${scenario.name}: ${error.message}\nServer stderr:\n${detail}`
                : `${scenario.name}: ${error.message}`);
        } finally {
            if (socket && socket.readyState === WebSocket.OPEN) {
                socket.close();
            }
            if (server.exitCode === null) {
                const exited = new Promise((resolve) => server.once("exit", resolve));
                server.kill("SIGTERM");
                await Promise.race([exited, delay(2_000).then(() => server.kill("SIGKILL"))]);
            }
        }
    }
    console.log(`All ${scenarios.length} integration scenarios passed.`);
}

function resolveReferences(value, captures) {
    if (Array.isArray(value)) {
        return value.map((item) => resolveReferences(item, captures));
    }
    if (value && typeof value === "object") {
        if (Object.keys(value).length === 1 && typeof value.$ref === "string") {
            const [captureName, property] = value.$ref.split(".");
            assert(captures[captureName], `Unknown or not-yet-captured reference: ${value.$ref}`);
            assert(property in captures[captureName], `Reference property does not exist: ${value.$ref}`);
            return captures[captureName][property];
        }
        return Object.fromEntries(Object.entries(value).map(([key, item]) =>
            [key, resolveReferences(item, captures)]));
    }
    return value;
}

function assertSubset(actual, expected, path) {
    assert(actual !== null && typeof actual === "object",
        `${path} must be an object`);
    for (const [key, expectedValue] of Object.entries(expected)) {
        assert(Object.hasOwn(actual, key), `${path} is missing field ${key}`);
        const actualValue = actual[key];
        if (expectedValue !== null && typeof expectedValue === "object" && !Array.isArray(expectedValue)) {
            assertSubset(actualValue, expectedValue, `${path}.${key}`);
        } else {
            assert.deepEqual(actualValue, expectedValue,
                `${path}.${key} did not match expected value`);
        }
    }
}

main().catch((error) => {
    console.error(`Integration test failed: ${error.message}`);
    process.exitCode = 1;
});
