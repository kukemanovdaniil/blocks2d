</p>
  <img alt="blocks2dfulllogo" src="https://github.com/user-attachments/assets/a9f68815-0c72-445f-909b-f4184e3d6106" /><p align="center">
</p>

---

> 2D sandbox game. It runs on its own custom engine written in C++

> [!WARNING]
> **This project is currently being rewritten from scratch**. The information in this README may be outdated and not reflect the current state of the codebase.



# Installation

### Binaries (Latest Release)

* **[`Download`](https://github.com/kukemanovdaniil/blocks2d/releases/latest)**

---

### Source

* **From Git (Terminal)**
  ```sh
  git clone https://github.com/kukemanovdaniil/blocks2d && cd blocks2d
  ```

* **From GitHub (Web)**
  * Click on the green **"Code"** button at the top of this repository webpage
  * Select **"Download ZIP"** from the dropdown menu and unpack the archive






# Controls

### Movement
| Key / Action | Description |
| :--- | :--- |
| A, D | Movement |
| Space | Jump |
| Left Shift | Sprint |

### Camera
| Key / Action | Description |
| :--- | :--- |
| Mouse Wheel | Change Zoom |

### Gameplay Action
| Key / Action | Description |
| :--- | :--- |
| R | Change Build Mode |
| Left Click | Place Block |
| Right Click | Break Block |

### Hotkeys
| Key / Action | Description |
| :--- | :--- |
| F11 | Toggle Fullscreen |



# Screenshots

<p align="left">
  <img src="https://github.com/user-attachments/assets/ac4270e3-7531-43c8-9669-24c216a3ab47" "width="90%" />
  <img src="https://github.com/user-attachments/assets/dedad556-d694-4ade-86df-f5e14eae8313" "width="50%" />
  <img src="https://github.com/user-attachments/assets/dad1c714-e0b5-40f2-951c-8dab28795243" "width="50%" />
  <img src="https://github.com/user-attachments/assets/219ebb61-c6df-4189-b8d1-7c53b5e0ad88" "width="50%" />
</p>



# Build

### Linux (native)
```sh
cmake -B build_linux -DCMAKE_BUILD_TYPE=Release && cmake --build build_linux -j$(nproc)
```

---

### Cross-Compile Windows (Linux)

#### 1. Install MinGW

* **Debian**
  ```sh
  sudo apt install -y mingw-w64
  ```
* **Arch**
  ```sh
  sudo pacman -Syu --noconfirm x86_64-w64-mingw32-gcc
  ```
* **Fedora**
  ```sh
  sudo dnf install -y mingw64-gcc mingw64-gcc-c++
  ```

#### 2. Compile
```sh
cmake -B build_windows -DCMAKE_TOOLCHAIN_FILE=win64-toolchain.cmake -DCMAKE_BUILD_TYPE=Release && cmake --build build_windows -j$(nproc)
```

---

### Windows (native)
```sh
none, its placeholder
```

---

### Cross-Compile Linux (Windows)
```sh
none, its placeholder
```
