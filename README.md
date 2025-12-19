# Real-Time Motion Detection System

A high-performance motion detection application built with C++ and OpenCV. Uses the MOG2 (Mixture of Gaussians) background subtraction algorithm for professional-grade motion detection.

![C++](https://img.shields.io/badge/C++-17-blue.svg)
![OpenCV](https://img.shields.io/badge/OpenCV-4.12-green.svg)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux-lightgrey.svg)
![License](https://img.shields.io/badge/License-MIT-yellow.svg)

---

## Features

- **MOG2 Algorithm** - Professional background subtraction for accurate detection
- **Real-time Processing** - Low latency video processing (~30 FPS)
- **Multi-View Display** - See original, mask, and detection simultaneously
- **Adjustable Sensitivity** - Fine-tune detection with keyboard controls
- **Screenshot Capture** - Save frames with detected motion
- **Timestamp Overlay** - Security camera style timestamp
- **FPS Counter** - Real-time performance monitoring
- **Color-Coded Alerts** - Green/Orange/Red based on motion intensity

---

## Quick Start

### Prerequisites

- C++ compiler (GCC/MinGW)
- OpenCV 4.x
- Qt6 (for GUI)

### Installation (Windows with MSYS2)

1. Clone the repository
```bash
git clone https://github.com/Moncef-Bj/realtime-motion-detection.git
cd realtime-motion-detection
```

2. Compile
```bash
g++ src/main.cpp -o motion_detection.exe -Iinclude -IC:/msys64/mingw64/include/opencv4 -LC:/msys64/mingw64/lib -lopencv_core -lopencv_highgui -lopencv_videoio -lopencv_imgproc -lopencv_video -lopencv_imgcodecs
```

3. Run
```bash
./motion_detection.exe
```

---

## Controls

| Key | Action |
|-----|--------|
| `Q` | Quit application |
| `R` | Reset background model |
| `+` / `=` | Increase sensitivity |
| `-` | Decrease sensitivity |
| `S` | Save screenshot |
| `M` | Toggle multi-view mode |

---

## How It Works

1. **Background Subtraction (MOG2)** - Learns the static background and identifies moving foreground
2. **Thresholding** - Removes shadows and noise from the motion mask
3. **Morphological Operations** - Cleans up the mask
4. **Contour Detection** - Finds the boundaries of motion areas
5. **Visualization** - Draws bounding boxes with color-coded alerts

---

## Project Structure
```
realtime-motion-detection/
├── README.md
├── LICENSE
├── include/
│   └── motion_detector.hpp
└── src/
    └── main.cpp
```

---

## License

MIT License - see [LICENSE](LICENSE) for details.
```

---

## Pour mettre à jour

1. Remplace le contenu de `README.md` avec ce texte
2. Sauvegarde (`Ctrl + S`)
3. Push sur GitHub :
```
git add README.md
git commit -m "Clean up README"
git push