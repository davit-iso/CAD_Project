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

At the prompt, enter a JSON array containing the action and its parameters.
For example, to create a point at `(3, 5, 4)`, enter:

```json
[1, 0, [3, 5, 4]]
```

Every request must be a JSON array. The client sends the array directly to the
server.

Responses contain a `success` flag and either a `result` or an `error`.
Enter `exit` at the request prompt to disconnect.

### Send requests from a JSON file

For automated requests, edit `client/requests.json`. The file must contain a
JSON array, and every item must be a request array. From the `client` directory,
run:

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









**********************************************************
#################------README BY ME------#################
**********************************************************

About program
With our program you can create simple geometrical objects like Point, Line and Circle on a Plane.

------------------------------------------------------------------------------------------------------------------------------------------------
Rule 1 - At first you must create a Plane and after that you will be able to create objects on a Plane.
------------------------------------------------------------------------------------------------------------------------------------------------

----------------------------------------------------
----------------PLANE ACTION------------------------
----------------------------------------------------

1. -----Creation-----
For Plane Creation - PlaneAction

[0, 0, [center_x, center_y, center_z], [dir1_x, dir1_y, dir1_z], [dir2_x, dir2_y, dir2_z], [cross_prod_x, cross_prod_y, cross_prod_z], size]

0 - PlaneAction(first 0 for all actions with Plane)
0 - creation(second 0)
[center_x, center_y, center_z] - center coordinates
[dir1_x, dir1_y, dir1_z] - first direction
[dir2_x, dir2_y, dir2_z] - second direction
[cross_prod_x, cross_prod_y, cross_prod_z] - cross product(normal)
size - double size(Plane is square, and size is the edge's size)

1. Center must contains maximum 2 nonzero component and be on the Plane
2. Direction 1, Direction 2 and Cross Product must contain only 1 component |1|, and other must be 0
3. Cross product must be perpendicular to Direction 1 and Direction 2
------------------------------------------------------------------------------------------------------------------------------------------------
Rule 2 - If you have an active Plane, you can't create another one or do anything with another Planes. For that, you must save the active Plane.
------------------------------------------------------------------------------------------------------------------------------------------------
If you don't have a Plane, your first created Plane will be active automatically. And every time, when there is no any active Plane and we are creating, that will be active automatically.
------------------------------------------------------------------------------------------------------------------------------------------------

2. ------------Save Active Plane-------------
[0, 1]
1 - save [1]

3. ------------Select Plane------------------
[0, 2, id]
2 - select [1]
id - plane for selection [2]

When you create a plane, keep these notes:
1. Direction 1 must be perpendicular with direction 2, and both with cross product
2. In direction vectors and cross product must be only 1 component 1 or -1, and others must be 0



------------------------------------------------------------------------------------------------------------------------------------------------
Rule 3 - When you create any object or update it, it first will be passed checking, like if Point or Line on Plane, and after that it will be created or updated.
------------------------------------------------------------------------------------------------------------------------------------------------


When we do any Action, we parse the request, in Action Dispatcher we check if we have an active plane. We check it with our manager, in manager we store our all planes, and on planes we store all our objects(each plane stores his own objects). Then in each Action class we check if logicaly the action is true, and after that we are executing the action. Besides when we want to do with any object with his Action, we are checking if that object is on Active Plane.


----------------------------------------------------
----------------POINT ACTION------------------------
----------------------------------------------------

1. -----Creation-----
We are remember Rule 1, Rule 3

[1, 0, [x, y, z]]

1 - Point Action [0]
0 - create Point [1]
[x, y, z] - coordinates [2]

2. -----Update-----
[1, 1, id, [x, y, z]]
similar with creation
id - which point must be changed

----------------------------------------------------
----------------LINE ACTION-------------------------
----------------------------------------------------

We are remember Rule 1, Rule 3

1. -----Creation-----
[2, 0, [x, y, z], [x, y, z]]

2 - Line Action [0]
0 - create Line [1]
[x, y, z] - start point [2]
[x, y, z] - end point [3]

2. -----Update-----
[2, 1, id, [x, y, z], [x, y, z]]
1 - update action [1]
id - what line to update [2]


-----------------------------------------------------
----------------CIRCLE ACTION------------------------
-----------------------------------------------------

We are remember Rule 1, Rule 3

1. -----Creation-----
[3, 0, [x, y, z], radius]

3 - Circle Action [0]
0 - create Circle [1]
[x, y, z] - center coordinates [2]
radius - radius size (double) [3]

2. -----Update-----
[3, 1, id, [x, y, z], radius]
1 - update circle [1]
id - what circle to update

---------------------------------------------------------------------------
HINTS
---------------------------------------------------------------------------

1. [first_index , ... ] - every time, when first index is
0 - PlaneAction
1 - PointAction
2 - LineAction
3 - CircleAction
4 - DeleteAction

2. [ , second_index , ...] - every time, when you use Point, Line and Circle Actions, second index when 
0 - Creation
1 - Update


------------------
Use Ctrl + C for interupting server, after that you can start it again without addition

But if you use Ctrl + Z instead Ctrl + C, you must finish the current process, and start it again
ss -ltnp 'sport = :8080'      checking pid
kill -KILL (pid)              killing process


------------------