<p align="center">
  <img alt="blocks2dfulllogo" src="https://github.com/user-attachments/assets/a9f68815-0c72-445f-909b-f4184e3d6106" />
</p>


---

> Blocks2D is a cross-platform 2D sandbox game powered by a custom engine written in modern C++ (C++23) and OpenGL.

I started this project with two main goals in mind:

* **Performance on low-end hardware** — keeping memory usage low and frame rates stable even on older laptops without a dedicated GPU.
* **Open-source learning resource** — building a clean, modular engine architecture that beginners can actually read, understand, and learn from without getting lost in millions of lines of code.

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

### Hotkeys (global)
| Key / Action | Description |
| :--- | :--- |
| F1 | Toggle UI Visibility |
| F11 | Toggle Fullscreen |



# Screenshots

<p align="left">
  <img src="https://github.com/user-attachments/assets/f95506b2-17c0-4f8f-bb7e-cdbb72b6d388" width="100%" />
  <img src="https://github.com/user-attachments/assets/dedad556-d694-4ade-86df-f5e14eae8313" width="32%" />
  <img src="https://github.com/user-attachments/assets/dad1c714-e0b5-40f2-951c-8dab28795243" width="32%" />
  <img src="https://github.com/user-attachments/assets/219ebb61-c6df-4189-b8d1-7c53b5e0ad88" width="32%" />
</p>



# Architecture

One of the main goals of Blocks2D is to keep the codebase clean and easy to follow. Instead of using global singletons, the engine relies on explicit dependency injection and a clear separation between game logic and rendering.

<p align="left">
  <img src="https://github.com/user-attachments/assets/43857e64-b9c9-4ad7-b8ed-2a0733978861" width="90%" />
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

*Native Windows build instructions are coming soon (Windows binaries are currently cross-compiled from Linux via MinGW).*


---

### Cross-Compile Linux (Windows)

*Instructions for cross-compiling Linux builds from Windows are coming soon.*

