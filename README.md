# uptime

Windows version of the uptime command from GNU Coreutils.

## Features

- Default output similar to classic `uptime` tools
- `--pretty` for human-readable uptime duration
- `--raw` for raw second values
- `--since` for system boot timestamp
- `--version` and `--help`

## Build

Requirements:

- Microsoft C++ Build Tools (MSVC)
- Windows SDK

Build from the command line:

1. Open a **Developer PowerShell for VS** (or Developer Command Prompt)
2. Run:

```powershell
msbuild .\uptime\uptime.vcxproj /p:Configuration=Release /p:Platform=x64
```

## Usage

```powershell
uptime.exe
uptime.exe --pretty
uptime.exe --raw
uptime.exe --since
```

## License

This project is licensed under the **GNU GPL v3.0 or later**.
See [LICENSE](LICENSE).
