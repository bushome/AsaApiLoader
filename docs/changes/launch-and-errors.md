# Long install paths, clearer errors, exit codes for restart scripts

**Category:** bug fixes · **Affects:** server owners, restart scripts and server managers

## Problems

- **Long install paths:** the loader read its own path with the buffer size given in bytes where Windows expects characters, so a path longer than 260 characters could overflow the buffer.
- **Unclear error:** a failed API initialisation was reported as "Unknown Loader Result" (a missing `break` in the result handling).
- **Exit codes:** when the server couldn't be launched, or the API couldn't be found or loaded, the loader exited with code 0, so a restart script or server manager couldn't tell that anything went wrong. A failed launch also surfaced later as "Unable to Open Process" instead of the real error.

## Change

- The path buffer in both the loader and the `Version.dll` side loader grows until the whole path fits, so long install paths work instead of being cut off.
- A failed API initialisation says what failed.
- The process launch result is checked and its error reported. Launch failures exit with code 1 (and end the suspended server with 1). After a normal run, the server's own exit code is passed through. Process, thread and job handles are closed.

## How to verify it yourself

Run on a test server, never live.

**Exit codes**

1. Start the server from a script that waits and reports the exit code, for example a `.bat` with `START /wait AsaApiLoader.exe <your arguments>` followed by `echo Exit code %ERRORLEVEL%`.
2. Rename `ArkApi\AsaApi.dll` so the loader can't find it, and run the script.
3. **Stock 1.1.0:** `Api Missing!`, exit code 0. **Fork:** `Api Missing!`, exit code 1.
4. Restore the file. A normal run passes the server's own exit code through.

**Long install paths**

Install a test server under a folder whose full path to `ArkAscendedServer.exe` is longer than 260 characters (Windows long-path support must be on) and start it through the loader. Our tests didn't run this case; the buffer change was verified by reading the code.

## Testing

- Missing API (`ArkApi\AsaApi.dll` renamed), server started from a restart script with `START /wait`: the loader reports `Api Missing!` and exits with code 1, and the script logs it and restarts. Before the change the loader exited with 0.
- Normal launch: boots, API and plugins load.
- An install path longer than 260 characters was not run; the buffer change was checked by reading the code.

See [TESTING.md](../../TESTING.md).
