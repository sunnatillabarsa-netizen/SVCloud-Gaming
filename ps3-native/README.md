# Native PS3 app scaffold (PSL1GHT)

This folder now contains a minimal **PSL1GHT** project (`Makefile`, `source/main.c`, and `ICON0.PNG`) ready to compile into a `.pkg` using `ps3dev/PSL1GHT`.

## Build with GitHub Actions (easiest)
1. Push this repository to GitHub (branch `main`).
2. Open the **Actions** tab and run **Build PS3 PKG (PSL1GHT)**.
3. Download `ps3-cloud-gaming-pkg` from Artifacts.

## Build locally (Ubuntu / WSL2)
```bash
cd ps3-native
make pkg
```

## Important note
This minimal launcher initializes the DualShock 3 controller, prints a compatibility notice to stdout, and exits on `START` or `CIRCLE`. It does **not** stream GeForce NOW — the PS3 lacks a modern browser engine, WebRTC stack, and DRM.
