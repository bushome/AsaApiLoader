# Testing

How the loader changes in this fork were tested. Updated 2 December 2026.

The loader starts the ARK: Survival Ascended dedicated server and injects AsaApi. It was tested on a separate ASA test server running the live cluster's mods and plugin set. The full environment (game build, API build, plugin list) is in the AsaApi fork's [TESTING.md](https://github.com/bushome/AsaApi/blob/master/TESTING.md).

| Check | How | Result |
|---|---|---|
| Normal launch | Server started through `AsaApiLoader.exe` | Boots, API loads, plugins load |
| Missing API | `ArkApi\AsaApi.dll` renamed, server started from the restart script (`START /wait`) | `Api Missing!`, exit code 1, the script logs `Server exited with code 1` and restarts. Before the change the loader exited with 0, so a restart script couldn't tell |
| Rebuilt with fmt 12.2.1 and `/utf-8` (1 Dec 2026) | Server started through the new build | Boots normally |
| Release zip | The AsaApi `v2.11-bb.1` release zip, which bundles this loader, unpacked on the test server and started | Reached `InitGame` with all plugins loaded |
| Version information | File properties of `AsaApiLoader.exe` and `Version.dll` | Show 1.1.0 |

## Not covered

- An install path longer than 260 characters. The buffer change (it now grows until the path fits) was checked by reading the code, not by running from such a path.
- `Version.dll` 2.0.0 without `AsaApi.dll` was checked with a small stand-in program, not with the server.
- The `Version.dll` side loader was built and released, but this server starts through `AsaApiLoader.exe`.
