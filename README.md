# AsaApiLoader
Loads the ASA Api

Place this loader in the same directory as the Ark Ascended Server and run this loader instead of the Server to enable the Ark Ascended Server API.

## About this fork

This is an independently maintained fork of [ArkServerApi/AsaApiLoader](https://github.com/ArkServerApi/AsaApiLoader), based on 1.1.0. It is not affiliated with the ArkServerApi team, and the changes in it are maintained here, separately from the upstream project. Prebuilt binaries are on this repository's [Releases](https://github.com/bushome/AsaApiLoader/releases) page.

### Changes from AsaApiLoader 1.1.0

Each change has its own page in [docs/changes](docs/changes/README.md).

**Bug fixes**

- Long install paths work; a failed API initialisation says what failed; launch failures exit with code 1 so restart scripts and server managers can tell. [Details](docs/changes/launch-and-errors.md)
- With `Version.dll`, a missing or broken `ArkApi\AsaApi.dll` no longer keeps the server from starting: it runs without the API, and `logs\AsaApiLoader.log` says why. [Details](docs/changes/side-loader-without-api.md)

**Build and releases**

- Visual Studio 2026 (v145) with fmt 12.2.1; releases are published again for each `v*` tag; both binaries carry version information. [Details](docs/changes/build-and-releases.md)

### Testing

How this fork is tested: the test procedure, the game and API builds, every plugin on the test and live servers with its version, the results for each change, and what is not covered. See [TESTING.md](TESTING.md).

### Files in a release

| File | Use |
|---|---|
| `AsaApiLoader.exe` | Put it next to `ArkAscendedServer.exe` and start the server through it, with the same command-line arguments. |
| `Version.dll` | Side loader, an alternative to `AsaApiLoader.exe`: put it next to `ArkAscendedServer.exe` and start the server normally; it loads the API when the server starts. Useful when a host or server manager will only launch `ArkAscendedServer.exe`. |
| `*.pdb` | Debug symbols, only needed for crash analysis. |

Use one method or the other, not both: if you start the server through `AsaApiLoader.exe`, do not leave `Version.dll` in the server folder.

## AI assistance

The code reviews and the changes in this fork were done with the help of AI models: Claude Opus 5.5 and GPT 6.2 Sol. Every change is tested privately on a separate test server first, then runs on the maintainer's live production cluster, where it gets further review under real player load before and after release. The results and the steps to check them yourself are in [docs/changes](docs/changes/README.md) and [TESTING.md](TESTING.md).

The coding conventions and the review and testing process are documented in [bushome/standards](https://github.com/bushome/standards).
