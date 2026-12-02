# AsaApiLoader
Loads the ASA Api

Place this loader in the same directory as the Ark Ascended Server and run this loader instead of the Server to enable the Ark Ascended Server API.

## About this fork

This is a maintained fork of [ArkServerApi/AsaApiLoader](https://github.com/ArkServerApi/AsaApiLoader). The fixes below are offered upstream in [PR #2](https://github.com/ArkServerApi/AsaApiLoader/pull/2); until that is merged, prebuilt binaries are on this fork's [Releases](https://github.com/bushome/AsaApiLoader/releases) page.

### Changes from upstream (1.1.0)

- **Long install paths:** the loader's own path was read with the buffer size given in bytes instead of characters, so a path over 260 characters overflowed it. The buffer now grows until the path fits.
- **Clearer errors:** a failed API initialisation was reported as "Unknown Loader Result"; it now says what failed.
- **Exit codes for restart scripts:** if the server cannot be launched, or the API cannot be found or loaded, the loader exits with code 1 so a restart script or server manager can tell.
- **Build:** Visual Studio 2026 (v145 toolset) and an updated vcpkg baseline (fmt 12.2.1).
- **Releases:** the GitHub Actions workflow works again (it used retired actions) and publishes a release for each `v*` tag.
- **Version information:** both binaries show their version under Properties > Details. *(This fork only.)*

### Testing

How this fork is tested: the test procedure, the game and API builds, every plugin on the test and live servers with its version, the results for each change, and what is not covered. See [TESTING.md](TESTING.md).

### Files in a release

| File | Use |
|---|---|
| `AsaApiLoader.exe` | Put it next to `ArkAscendedServer.exe` and start the server through it, with the same command-line arguments. |
| `Version.dll` | Side loader, an alternative to `AsaApiLoader.exe`: put it next to `ArkAscendedServer.exe` and start the server normally; it loads the API when the server starts. Useful when a host or server manager will only launch `ArkAscendedServer.exe`. |
| `*.pdb` | Debug symbols, only needed for crash analysis. |

Use one method or the other, not both: if you start the server through `AsaApiLoader.exe`, do not leave `Version.dll` in the server folder.
