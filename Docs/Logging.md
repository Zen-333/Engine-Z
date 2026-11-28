# Engine Z Logging

Last updated: 28 November 2026

One log function, `EngineZ::Log`, is used by the engine and the games.
For the wider codebase, see [Architecture.md](Architecture.md).

## Using it

```cpp
#include <EngineZ/Core/Log.h>

EngineZ::Log(EngineZ::ELogState::Info, "Build: Debug");
EngineZ::Log(EngineZ::ELogState::Error, std::format("Failed to open device '{}'", DeviceName));
```

Each line shows who wrote it, the state, the file and the line:

```
[Game - Info - Main.cpp - 12] Build: Debug
[EngineZ - Error - SDLGPUDevice.cpp - 48] Failed to open device 'GPU 0'
```

* Build the text with `std::format` before the call. `Log` takes one message.
* Never pass the last argument, `std::source_location`. The compiler fills it in.
* In a `.cpp` file, `using EngineZ::Log;` and `using EngineZ::ELogState;` shorten the calls. Never do this in a header.

## States

| State | Use it for | Program afterwards |
|---|---|---|
| `Info` | A normal milestone | Continues |
| `Warning` | Something unexpected that was handled | Continues |
| `Error` | An operation failed | The operation stops, the program continues |
| `Fatal` | The program cannot go on | The caller stops the program |

`Fatal` is only a label. `Log` never closes the program, the code that logs a Fatal line must.

## Who wrote the line

`Log` reads the path of the file that called it. The last folder named `Games` or `EngineZ` in that path decides the label: `Game` or `EngineZ`.
If neither folder is in the path, the label is `Unknown`. Renaming either folder causes this.

## Limits

* Console only. No file output and no timestamps.
* Colours work on Windows only, and only when the output is a console.
* Not built for threads. Lines written at the same time can be mixed together.
* Every line is flushed straight away, so never log every frame.