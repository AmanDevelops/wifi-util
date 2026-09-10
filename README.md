# Fastest Wi-Fi Login Utility

A high-performance, lightweight C utility designed for instant Wi-Fi gateway authentication on Linux systems (optimized for Debian/Ubuntu).

## Features
- **Ultra-fast:** Written in pure C for minimal overhead.
- **Smart Connectivity:** Automatically skips login if internet access is already detected.
- **Multi-Account Support:** Retries with multiple credentials if the first one fails.
- **Verbose Logging:** Real-time feedback on connection status and server responses.

## Prerequisites
- `gcc` (GNU Compiler Collection)
- Standard Linux networking environment

## Installation

### 1. Clone or Download
Ensure you are in the project directory:
```bash
git clone <repository-url>
cd wifi_login_binary
```

### 2. Configure Credentials
Open `wifi_login.c` and add your account details to the `credentials` array:
```c
Credential credentials[] = {
    {"your_username", "your_password"},
    {"another_account", "another_pass"}, // Optional
};
```

### 3. Compile
Build the optimized binary:

#### Using make
```bash
make
```

### Manual
```bash
gcc -O3 wifi_login.c -o wifi
```

### 4. Install to Path
To use the `wifi` command from anywhere, move it to your local bin directory:
```bash
mkdir -p ~/.local/bin
cp wifi ~/.local/bin/wifi
chmod +x ~/.local/bin/wifi
```
*Note: Ensure `~/.local/bin` is in your `$PATH`. You can check this by running `echo $PATH`. If it's missing, add `export PATH="$HOME/.local/bin:$PATH"` to your `~/.bashrc`.*

## Usage
Simply type the command in your terminal:
```bash
wifi
```

## How it Works
1. **Connectivity Check:** It sends an HTTP request to `connectivitycheck.gstatic.com/generate_204` to accurately distinguish between true internet access (HTTP 204) and captive portal redirection.
2. **Login Request:** If offline, it sends a high-speed HTTP POST request directly to the gateway (`172.16.16.16:8090`).
3. **Validation:** It parses the XML response to confirm a `LIVE` status.
4. **Verification:** It performs one final connectivity check to ensure the login actually granted internet access.

## Manual Recompilation
If you change your passwords, simply update `wifi_login.c` and run:
```bash
gcc -O3 wifi_login.c -o wifi && cp wifi ~/.local/bin/wifi
```
