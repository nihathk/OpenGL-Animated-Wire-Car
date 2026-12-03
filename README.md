# OpenGL Animated Wire Car

An interactive 3D car simulation built in **C++** using **OpenGL** and **GLUT (FreeGLUT)**, developed as a Computer Graphics (CSE 411) final project. The application demonstrates hierarchical 3D modeling via the OpenGL matrix stack, Phong-style lighting and material properties, atmospheric fog depth queuing, real-time wheel rotation, interactive front-wheel steering, and a synchronized dual-window viewport system.

---

## Features

- **Hierarchical 3D Modeling (`glPushMatrix` / `glPopMatrix`):**
  - **Car Chassis (`drawCar`):** Root parent node rendered as a scaled rectangular solid (`2.0 × 1.0 × 3.0`) with a high-shininess orange finish.
  - **Drivetrain (`drawShaft`, `drawAxle`):** Central longitudinal drive shaft (`0.2 × 0.2 × 3.0`) and front/rear transverse axles (`3.0 × 0.1 × 0.1`) rendered in dark metallic gray.
  - **Steering System (`drawSteeringSystem`):** Steering column anchored at the front axle/shaft intersection, tilted `20°` toward the driver, and topped with a navy-blue torus steering wheel.
  - **Wheels (`drawTire`):** Four black `glutSolidTorus` tires. Rear wheels spin continuously around the X-axis (`wheelSpin`), while front wheels combine Y-axis steering rotation (`frontWheelAngle`, clamped to `±45°`) with X-axis rolling motion.
- **Synchronized Dual-Window Viewports:**
  - **Main Window (*Ana Pencere*, `500×500`):** Interactive perspective camera (`60°` FOV) with mouse-controlled orbit and zoom.
  - **Secondary Window (*Bonus Pencere*, `500×500`):** Fixed-target `gluLookAt` viewport featuring a right-click context menu for switching between preset **Top**, **Left**, **Right**, and **Front** camera angles.
- **Real-Time Animation (~60 FPS):** Timer callback (`glutTimerFunc(16, myIdle, 0)`) continuously updates wheel rotation (`-5°` per tick) and refreshes both windows in sync.
- **Lighting, Materials & Fog (`setupLightingAndFog`):**
  - Positional white light source (`GL_LIGHT0` at `(10, 20, 10)`), depth buffering (`GL_DEPTH_TEST`), and automatic normal rescaling (`GL_NORMALIZE`).
  - Custom `setMaterial(r, g, b, shininess)` helper configuring ambient, diffuse, specular, and shininess properties per part.
  - Exponential-squared atmospheric fog (`GL_FOG` with `GL_EXP2`, density `0.03`) blended into a neutral gray background for depth perception.

---

## Scene Hierarchy

```mermaid
flowchart TD
    Root["drawCar() — Root Matrix"]
    Body["Car Body (Scaled Cube: 2.0 × 1.0 × 3.0)"]
    Steering["drawSteeringSystem() — Translate(0, -0.5, -1.5), Rotate(20° X)"]
    Column["Steering Column (Scaled Cube: 0.1 × 1.5 × 0.1)"]
    WheelRim["Steering Wheel (Solid Torus: r=0.05, R=0.3)"]
    Shaft["drawShaft() — Drive Shaft (Scaled Cube: 0.2 × 0.2 × 3.0)"]
    RearGroup["Rear Axle Group — Translate(0, -0.5, 1.5)"]
    RearAxle["drawAxle() (Scaled Cube: 3.0 × 0.1 × 0.1)"]
    RR["Right Rear Tire — Rotate(wheelSpin X)"]
    RL["Left Rear Tire — Rotate(wheelSpin X)"]
    FrontGroup["Front Axle Group — Translate(0, -0.5, -1.5)"]
    FrontAxle["drawAxle() (Scaled Cube: 3.0 × 0.1 × 0.1)"]
    FR["Right Front Tire — Rotate(frontWheelAngle Y) → Rotate(wheelSpin X)"]
    FL["Left Front Tire — Rotate(frontWheelAngle Y) → Rotate(wheelSpin X)"]

    Root --> Body
    Root --> Steering
    Steering --> Column
    Steering --> WheelRim
    Root --> Shaft
    Root --> RearGroup
    RearGroup --> RearAxle
    RearGroup --> RR
    RearGroup --> RL
    Root --> FrontGroup
    FrontGroup --> FrontAxle
    FrontGroup --> FR
    FrontGroup --> FL
```

---

## Controls

### Main Window (*Ana Pencere*)

| Input | Action |
| :--- | :--- |
| `A` / `a` | Steer front wheels **left** (`+5°` per press, max `+45°`) |
| `S` / `s` | Steer front wheels **right** (`-5°` per press, min `-45°`) |
| **Left Mouse Click + Drag** | Orbit camera horizontally and vertically around the car |
| **Right Mouse Click + Drag** | Zoom camera in and out |
| `ESC` | Exit the application |

### Secondary Window (*Bonus Pencere*)

| Input | Menu Option | Camera Position `(X, Y, Z)` |
| :--- | :--- | :--- |
| **Right Mouse Click** | *Üstten Görünüm* (Top View) | `(0.1, 20.0, 0.0)` |
| **Right Mouse Click** | *Soldan Görünüm* (Left View) | `(-20.0, 0.0, 0.0)` |
| **Right Mouse Click** | *Sağdan Görünüm* (Right View) | `(20.0, 0.0, 0.0)` |
| **Right Mouse Click** | *Önden Görünüm* (Front View) | `(0.0, 0.0, -20.0)` |

---

## Repository Structure

```text
OpenGL-Animated-Wire-Car/
├── EXECUTABLE BUILD/
│   ├── 221805088.exe              # Pre-built Windows executable
│   ├── freeglut.dll               # FreeGLUT runtime DLL
│   ├── glew32.dll                 # GLEW runtime DLL
│   └── glfw3.dll                  # GLFW runtime DLL
├── PRESENTATION/
│   └── 221805088_presentation.pdf # 9-slide project presentation
├── REPORT/
│   └── 221805088_report.pdf       # Project report with rendered views
├── SOURCE CODE/
│   └── 221805088.cpp              # Full C++ / OpenGL / GLUT implementation
├── LICENSE                        # Apache License 2.0
└── README.md
```

- **Source Code:** [SOURCE CODE/221805088.cpp](SOURCE%20CODE/221805088.cpp)
- **Project Report:** [REPORT/221805088_report.pdf](REPORT/221805088_report.pdf)
- **Presentation Slides:** [PRESENTATION/221805088_presentation.pdf](PRESENTATION/221805088_presentation.pdf)
- **Pre-Built Executable:** [EXECUTABLE BUILD/](EXECUTABLE%20BUILD/)

---

## Getting Started

### Option 1: Run the Pre-Built Windows Executable

1. Clone the repository:
   ```powershell
   git clone https://github.com/nihathk/OpenGL-Animated-Wire-Car.git
   cd OpenGL-Animated-Wire-Car
   ```
2. Launch the executable from the `EXECUTABLE BUILD` directory (keep the `.dll` files in the same folder):
   ```powershell
   cd "EXECUTABLE BUILD"
   .\221805088.exe
   ```

### Option 2: Build from Source (Windows)

**Prerequisites:**
- A C++ compiler (MinGW-w64 `g++` or MSVC / Visual Studio)
- FreeGLUT headers (`GL/glut.h`) and libraries (`freeglut`, `opengl32`, `glu32`)

**Compile with MinGW-w64 (`g++`):**
```powershell
g++ "SOURCE CODE/221805088.cpp" -o "EXECUTABLE BUILD/AnimatedCar.exe" -lfreeglut -lopengl32 -lglu32
```

*(Ensure `freeglut.dll` is in the same directory as the compiled `.exe` or on your system `PATH` when running.)*

---

## Author

**Nihat Harun Karadana** — [@nihathk](https://github.com/nihathk)

## License

This project is licensed under the [Apache License 2.0](LICENSE).
