# jonas-gba-emulator
A GBA emulator, where the goal is to eventually get it to run on a ESP32-S3. Also can run on Linux, for faster debugging purposes.

# Usage
## PC
- Clone the repository
- `cd jonas-gba-emulator`
- `cmake -S . -B build-desktop`
- `cmake --build build-desktop`
- `./build-desktop/platform/desktop/gba_desktop`

## ESP32
- Clone the repository
- `cd jonas-gba-emulator/platform/esp32/`
- `source ~/.espressif/tools/activate_idf_vx.x.x.sh`
- `idf.py build`
- `idf.py flash`