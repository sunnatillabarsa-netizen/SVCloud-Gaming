# PS3 Cloud Gaming — fixed starter project

## What was fixed
- Renamed misnamed web files so the demo works locally and on GitHub Pages:
  - `web/index` → `web/index.html` (with inline SVG favicon)
  - `web/style` → `web/style.css`
  - `web/app` → `web/app.js`
- Restored `download` → `.gitignore`.
- Replaced `ps3-native/NOT_IMPLEMENTED.c` with a minimal **PSL1GHT** project (`source/main.c`, `Makefile`, and `320×176` `ICON0.PNG`).
- Added `.github/workflows/build-ps3-pkg.yml` to build the `.pkg` automatically in GitHub Actions using `mayo2853/ps3dev-latest:latest`.

## How to get the `.pkg` file via GitHub Actions
1. Create a GitHub repository and upload all files from this folder (including `.github/`).
2. Go to **Actions → Build PS3 PKG (PSL1GHT) → Run workflow**.
3. Wait for the build to finish and download the `ps3-cloud-gaming-pkg` artifact (`.pkg` + `.self`).

## How to view the web demo
- Open `web/index.html` directly in any browser, or enable **Settings → Pages** to publish via `.github/workflows/pages.yml`.

## Compatibility note
This project is a **community prototype / minimal launcher**, not a working GeForce NOW client. PS3's legacy browser is not supported by NVIDIA GeForce NOW, and a `.pkg` wrapper cannot add modern browser engines, video codecs, or DRM.
