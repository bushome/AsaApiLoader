# `Version.dll`: the server starts without the API, and a log says why

New in 2.0.0. Only affects servers that use `Version.dll`; `AsaApiLoader.exe` still stops with `Api Missing!` and exit code 1.

## Problem

`Version.dll` runs while Windows loads the server. When `ArkApi\AsaApi.dll` was missing or couldn't be loaded, it refused to load, and Windows then ended the server with an error code that doesn't mention the API.

## Change

The server now starts without the API and its plugins. The reason and the Windows error code are added to `logs\AsaApiLoader.log` next to the server. The same happens when `AsaApi.dll` has no `InitApi`.

A server started this way has none of its plugins, so permission, shop and protection plugins are missing too. If that must not happen, start through `AsaApiLoader.exe`.

## How to verify

1. Put `Version.dll` next to `ArkAscendedServer.exe` on a test server and rename `ArkApi\AsaApi.dll`.
2. Start the server. It boots without the API.
3. `logs\AsaApiLoader.log` has a line `ArkApi\AsaApi.dll is missing. The server runs without the API and its plugins (error 126)`.
