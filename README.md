# CAD geometry WebSocket server

## Requirements

- CMake 3.16 or newer and a C++17 compiler
- Boost, nlohmann-json, and GoogleTest development packages
- Node.js and npm for the interactive client

## Quick commands

Run build commands from the project root:

```sh
cmake -S . -B build                  # configure (first time)
make -C build -j                     # build server and tests
make -C build clean                  # clean build outputs
make -C build run_tests              # run colored tests
./build/server                       # run server (terminal 1)
```

For a debug build with symbols and no optimization:

```sh
cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build-debug --parallel
./build-debug/server
```

In another terminal, run the client:

```sh
cd client
npm install                          # first time only
npm start                            # connect to ws://127.0.0.1:8080
```

## Build

Run these commands from the project root:

```sh
cmake -S . -B build
cmake --build build --parallel
```

This builds the server (`build/server`) and test runner
(`build/tests_runner`).

## Run tests

Run the test runner directly to see GoogleTest's green/red status markers
(`[ RUN ]`, `[ OK ]`, and `[ FAILED ]`):

```sh
cmake --build build --target run_tests
```

Or run the registered tests with verbose CTest output:

```sh
ctest --test-dir build --output-on-failure --verbose
```

## Run the server and connect the client

Start the server from the project root:

```sh
./build/server
```

It listens for WebSocket connections on port `8080`. In a second terminal,
start the interactive client:

```sh
cd client
npm install
npm start
```

The client connects to `ws://127.0.0.1:8080` by default. To connect to a
different endpoint, pass a WebSocket URL or set `WS_URL`:

```sh
npm start -- ws://host:8080
# or
WS_URL=ws://host:8080 npm start
```

At the prompts, enter an action name (`point`, `line`, or `circle`) and its `data` JSON
object. For example, enter `line` and then `{"operation":"get_length"}` to get
the current line length. The client sends requests in this format:

```json
{"action":"line","data":{"operation":"get_length"}}
```

Responses contain a `success` flag and either a `result` or an `error`.
Enter `exit` at the action prompt to disconnect.

### Send requests from a JSON file

For automated requests, edit `client/requests.json`. Each array item contains
an `action` and its `data` object. From the `client` directory, run:

```sh
npm run automate
```

The script sends each request in order, prints its response, and exits with a
non-zero status if a request fails. To use a different request file or server:

```sh
npm run automate -- ./other-requests.json ws://host:8080
```

Alternatively, set `WS_URL` to select the server while using the default
`requests.json`.


##############
Use Ctrl + C for interupting server, after that you can start it again without addition

But if you use Ctrl + Z instead Ctrl + C, you must finish the current process, and start it again
ss -ltnp 'sport = :8080'      checking pid
kill -KILL (pid)              killing process






#################

