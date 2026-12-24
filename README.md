# CAD geometry WebSocket server

## Requirements

- CMake 3.16 or newer and a C++17 compiler
- Boost, nlohmann-json, and GoogleTest development packages
- Node.js and npm for the interactive client
- gcovr (optional, for code coverage reports)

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

## AddressSanitizer

Configure a separate debug build with AddressSanitizer enabled:

```sh
cmake -S . -B build-asan \
  -DENABLE_ASAN=ON \
  -DCMAKE_BUILD_TYPE=Debug
cmake --build build-asan --parallel
```

Run the GoogleTest suite under AddressSanitizer:

```sh
ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 \
  build-asan/tests_runner --gtest_color=yes
```

Run the WebSocket integration test under AddressSanitizer:

```sh
ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 \
  ctest --test-dir build-asan --output-on-failure \
  -R '^websocket_integration$'
```

Run the complete CTest suite under AddressSanitizer:

```sh
ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 \
  ctest --test-dir build-asan --output-on-failure
```

To run the server directly under AddressSanitizer:

```sh
ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 build-asan/server 8080
```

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

The CTest suite also includes a WebSocket integration test. Scenarios are
listed in `client/integration_scenarios.json`; each scenario starts a fresh
server process, so planes and objects from other scenarios cannot affect it.
Steps within one scenario share state and can refer to an ID captured earlier
with `{"$ref":"name.ID"}`.

Install the WebSocket client dependency and build the server:

```sh
npm install --prefix client
cmake -S . -B build
cmake --build build --target server
```

Run the JavaScript integration tests directly:

```sh
node client/integration_test.js build/server client/integration_scenarios.json
```

Or run only the registered WebSocket integration test through CTest:

```sh
ctest --test-dir build --output-on-failure --verbose -R websocket_integration
```

CMake registers the test when Node.js is available.
The final scenario runs every request in `client/requests.json` in order against
one fresh server and checks that every request receives a valid response.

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

## Code coverage

Install gcovr and configure a separate coverage build:

```sh
pip install gcovr
cmake -S . -B build-coverage -DENABLE_COVERAGE=ON -DCMAKE_BUILD_TYPE=Debug
```

Then choose one coverage command:

```sh
# GTest coverage only
cmake --build build-coverage --target coverage-gtest

# Integration-scenario coverage only
cmake --build build-coverage --target coverage-integration

# GTest and integration-scenario coverage together
cmake --build build-coverage --target coverage-all
```

Each command clears previous `.gcda` data, runs the selected tests, and creates
an HTML report and XML report:

- GTest only: `build-coverage/coverage/gtest/index.html`
- Integration only: `build-coverage/coverage/integration/index.html`
- Both: `build-coverage/coverage/all/index.html`

The HTML report can be opened directly in a browser.






**********************************************************
#################------README BY ME------#################
**********************************************************

About program
With our program you can create simple geometrical objects like Point, Line and Circle on a Plane. After creation we can extrude it if our geometrical object is contour.

------------------------------------------------------------------------------------------------------------------------------------------------
Rule 1 - At first you must create a Plane and after that you will be able to create objects on a Plane.
------------------------------------------------------------------------------------------------------------------------------------------------

----------------------------------------------------
----------------PLANE ACTION------------------------
----------------------------------------------------

1. -----Creation-----
For Plane Creation - PlaneAction
ID can be from 6000000001 to 8000000000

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
3. Cross product must be perpendicular to Direction 1 and Direction 2, and nonzero component must correspond with center zero component(for scalar product)
4. Plane size must be in [100, 2000] range
5. center coordinates must be in range (-1000, 1000)
------------------------------------------------------------------------------------------------------------------------------------------------
Rule 2 - If you have an active Plane, you can't create another one or do anything with another Planes. For that, you must save the active Plane.
------------------------------------------------------------------------------------------------------------------------------------------------
If you don't have a Plane, your first created Plane will be active automatically. And every time, when there is no any active Plane and we are creating, that will be active automatically.
------------------------------------------------------------------------------------------------------------------------------------------------

Response examples of creation plane
--------------------------------------------------------------------------------------------
{
    "result": {
        "ID": 6000000001,
        "center": {
            "x": 5,
            "y": -2,
            "z": 0
        },
        "cross_product": {
            "x": 0,
            "y": 0,
            "z": -1
        },
        "dir1": {
            "x": 1,
            "y": 0,
            "z": 0
        },
        "dir2": {
            "x": 0,
            "y": -1,
            "z": 0
        },
        "result": "Plane created successfully",
        "size": 101
    },
    "success": true
}
--------------------------------------------------------------------------------------------
{
    "error": "Please, read readme again, incorrect input for Plane!",
    "success": false
}
--------------------------------------------------------------------------------------------
{
    "error": "There is an active Plane!!!",
    "success": false
}
--------------------------------------------------------------------------------------------

2. ------------Save Active Plane-------------
[0, 1]
1 - save [1]

For saving active plane there must be active Plane.

Response example of saving plane
--------------------------------------------------------------------------------------------
{
    "result": [
        "The Plane saved successfully"
    ],
    "success": true
}
--------------------------------------------------------------------------------------------
{
    "error": "Wrong input for Saving Plane, read readme again, please!",
    "success": false
}
--------------------------------------------------------------------------------------------

3. ------------Select Plane------------------
[0, 2, id]
2 - select [1]
id - plane for selection [2]

Response examples of selected plane
--------------------------------------------------------------------------------------------
{
    "error": "Wrong ID while selecting Plane!",
    "success": false
}
--------------------------------------------------------------------------------------------
{
    "error": "Wrong input for Selecting Plane, read readme again, please!",
    "success": false
}
--------------------------------------------------------------------------------------------
{
    "result": {
        "ID": 6000000002,
        "center": {
            "x": 0,
            "y": 5,
            "z": -7
        },
        "cross_product": {
            "x": -1,
            "y": 0,
            "z": 0
        },
        "dir1": {
            "x": 0,
            "y": 1,
            "z": 0
        },
        "dir2": {
            "x": 0,
            "y": 0,
            "z": 1
        },
        "result": "Plane selected successfully",
        "size": 209
    },
    "success": true
}
--------------------------------------------------------------------------------------------


For selection there must be no active Plane.

------------------------------------------------------------------------------------------------------------------------------------------------
Rule 3 - When you create any object or update it, it first will be passed checking, like if Point or Line on Plane, and after that it will be created or updated.
------------------------------------------------------------------------------------------------------------------------------------------------

----------------------------------------------------
----------------POINT ACTION------------------------
----------------------------------------------------

1. -----Creation-----
We are remember Rule 1, Rule 3
ID can be from 1 to 2000000000 

[1, 0, [x, y, z]]

1 - Point Action [0]
0 - create Point [1]
[x, y, z] - coordinates [2]

Point creation examples
--------------------------------------------------------------------------------------------
{
    "error": "There is no active Plane for this Point action!",
    "success": false
}
--------------------------------------------------------------------------------------------
{
    "result": {
        "ID": 2,
        "result": "Point created successfully",
        "x": 4,
        "y": 5,
        "z": 0
    },
    "success": true
}
--------------------------------------------------------------------------------------------

2. -----Update-----
[1, 1, id, [x, y, z]]
similar with creation
id - which point must be changed

Point update examples
--------------------------------------------------------------------------------------------
{
    "result": {
        "ID": 2,
        "result": "Point updated successfully",
        "x": 3,
        "y": 4,
        "z": 0
    },
    "success": true
}
--------------------------------------------------------------------------------------------
{
    "error": "There is no Point with ID - 2 on the ACTIVE PLANE!",
    "success": false
}
--------------------------------------------------------------------------------------------



----------------------------------------------------
----------------LINE ACTION-------------------------
----------------------------------------------------

We are remember Rule 1, Rule 3
ID can be from 2000000001 to 4000000000

1. -----Creation-----
[2, 0, [x, y, z], [x, y, z]]

2 - Line Action [0]
0 - create Line [1]
[x, y, z] - start point [2]
[x, y, z] - end point [3]

Line created examples
--------------------------------------------------------------------------------------------
{
    "result": {
        "ID": 2000000001,
        "length": 14.142135623730951,
        "p1": {
            "x": 0,
            "y": 0,
            "z": 0
        },
        "p2": {
            "x": 0,
            "y": 10,
            "z": 10
        },
        "result": "Line created successfully",
        "unit": {
            "x": 0,
            "y": 0.7071067812,
            "z": 0.7071067812
        }
    },
    "success": true
}
--------------------------------------------------------------------------------------------
{
    "error": "Line endpoints must be on the active Plane",
    "success": false
}
--------------------------------------------------------------------------------------------
Line's start point and end point must be on Plane.

2. -----Update-----
[2, 1, id, [x, y, z], [x, y, z]]
1 - update action [1]
id - what line to update [2]

Line updated examples
--------------------------------------------------------------------------------------------
{
    "result": {
        "ID": 2000000001,
        "length": 26.870057685088806,
        "p1": {
            "x": 0,
            "y": 1,
            "z": 1
        },
        "p2": {
            "x": 0,
            "y": 20,
            "z": 20
        },
        "result": "Line updated successfully",
        "unit": {
            "x": 0,
            "y": 0.7071067812,
            "z": 0.7071067812
        }
    },
    "success": true
}
--------------------------------------------------------------------------------------------

--------------------------------------------------------------------------------------------


-----------------------------------------------------
----------------CIRCLE ACTION------------------------
-----------------------------------------------------

We are remember Rule 1, Rule 3
ID can be from 4000000001 to 6000000000

1. -----Creation-----
[3, 0, [x, y, z], radius, normal]

3 - Circle Action [0]
0 - create Circle [1]
[x, y, z] - center coordinates [2]
radius - radius size (double) [3]
normal - required normal perpendicular to the circle and parallel to the active Plane normal [4]

Circle creation examples
---------------------------------------------------------------------------------------------------
{
    "result": {
        "ID": 4000000001,
        "center": {
            "x": 0,
            "y": 5,
            "z": -7
        },
        "normal": {
            "x": -1,
            "y": 0,
            "z": 0
        },
        "radius": 4.5,
        "result": "Circle created successfully"
    },
    "success": true
}
---------------------------------------------------------------------------------------------------
{
    "error": "Invalid Circle action request",
    "success": false
}
---------------------------------------------------------------------------------------------------
Circle center must be on Plane and all Circle too.

2. -----Update-----
[3, 1, id, [x, y, z], radius, normal]
1 - update circle [1]
id - what circle to update
normal - required normal perpendicular to the circle and parallel to the active Plane normal

Circle update examples
---------------------------------------------------------------------------------------------------
{
    "result": {
        "ID": 4000000001,
        "center": {
            "x": 0,
            "y": 10,
            "z": -10
        },
        "normal": {
            "x": -1,
            "y": 0,
            "z": 0
        },
        "radius": 2.5,
        "result": "Circle updated successfully"
    },
    "success": true
}
---------------------------------------------------------------------------------------------------
{
    "error": "Circle update request must contain ID, center, radius, and normal",
    "success": false
}
---------------------------------------------------------------------------------------------------


----------------------------------------------------
----------------DELETE ACTION-----------------------
----------------------------------------------------

Delete Action removes one or more Point, Line, or Circle objects from the active Plane.

1.Deleting objects on current Plane
[4, [id_1, id_2, ...]]
4 - Delete Action [0]
[1] - array of object IDs. IDs are looked up in the active Plane's Point, Line,
	  and Circle collections. IDs not present on the active Plane are skipped.

The response contains `deleted` and `skipped` ID arrays. IDs must be integers,
and the ID array must not be empty.

Delete elements examples
---------------------------------------------------------------------------
{
    "result": {
        "deleted": [],
        "result": "Delete action completed",
        "skipped": [
            18,
            2000000002,
            4000000002,
            9999999999
        ]
    },
    "success": true
}
---------------------------------------------------------------------------
{
    "error": "Delete request must have the format [4, [id, ...]]",
    "success": false
}
---------------------------------------------------------------------------

2.Deleting Planes
[5, [plane_id_1, plane_id_2, ...]]

5 - Plane Deletion Action [0] 
[plane_id_1, plane_id_2, ...] - Planes' ID [1]



--------------------------------------------------------------------------------------------------------
------------------------------------------EXTRUDE ACTION------------------------------------------------
--------------------------------------------------------------------------------------------------------

Extrude Action for extruding and it takes an array like this`
[6, depth, normal, [id_1, id_2, ...]]

6 - ExtrudeAction
depth - unsigned int, that must be > 1e-10 [0]
normal - Vector3D, that must be co-directed or counter-directed to plane's normal [1]
[id_1, id_2, ...] - array of objects' id, by which we want to extrude [2]

1. Before ExtrudeAction we must select the Plane, where we want to do extraction. 
2. We send the contour IDs with action.
3. The all ids must belong to the Active Plane(the Plane, that we selected before).
4. All ids' objects must form a contour.
5. If we send Circle for contour, we must send just 1 Circle in array(in this case we doesn't consider background objects).
6. If we send Lines, we must send just Lines(no Point, no Circle). The one Line's start point must correspond another one's end point. There should be no lines apart from the contour, that 
 -seperate contour
 -intersect contour
 -lay on another Line of contour
 -start from another Line of contour
 -inside of contour
 -outside of contour
7. The Lines of contour doesn't intersect with each other.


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