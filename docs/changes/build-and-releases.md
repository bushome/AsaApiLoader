# Build, releases and version information

**Category:** build and releases

- **Build:** Visual Studio 2026 (v145 toolset) and a current vcpkg baseline (fmt 10.1.1 to 12.2.1). fmt 11 and later need `/utf-8` on MSVC, so the loader compiles with it; all loader sources are ASCII, so nothing else changes.
- **Releases:** the GitHub Actions workflow used retired actions and failed; it runs on current versions again. The release step was gated on a tag but the workflow only ran on pushes to `main`, so it never fired; it now publishes a release for each `v*` tag. The release includes the `Version.dll` side loader.
- **Version information:** neither binary carried a version resource, so there was no way to tell which build a server runs. `AsaApiLoader.exe` and `Version.dll` both show their version (1.1.0) under Properties > Details.

## How to verify it yourself

1. Right-click `AsaApiLoader.exe` or `Version.dll` > Properties > Details: the version is shown (1.1.0). The stock 1.1.0 binaries show none.
2. Start a server through the new loader: it boots and loads the API and plugins as before.

## Testing

Server started through the rebuilt loader: boots normally. The AsaApi release zip that bundles this loader was unpacked on the test server and started: reached `InitGame` with all plugins loaded. File properties of both binaries show 1.1.0. See [TESTING.md](../../TESTING.md).
