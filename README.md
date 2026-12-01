# Computer Graphics & Virtual Reality Lab (CS373IA)

OpenGL (C/C++) lab programs for **Computer Graphics & Virtual Reality Lab (CS373IA)**, organized according to the lab manual syllabus.

## Part-A: OpenGL Lab Programs (C/C++)

| Prog No. | Laboratory Component | Date of Execution | Source Code |
| :---: | :--- | :---: | :--- |
| 01 | Bresenham's Line Drawing | 10/09/2026 | [`Part-A/01_bresenham_line_drawing.cpp`](Part-A/01_bresenham_line_drawing.cpp) |
| 02 | Bresenham's Circle Drawing | 17/09/2026 | [`Part-A/02_bresenham_circle_drawing.cpp`](Part-A/02_bresenham_circle_drawing.cpp) |
| 03 | Rectangle Spin (Double Buffer) | 24/09/2026 | [`Part-A/03_rectangle_spin_double_buffer.cpp`](Part-A/03_rectangle_spin_double_buffer.cpp) |
| 04 | Display Cylinder and Parallelepiped | 24/09/2026 | [`Part-A/04_cylinder_and_parallelepiped.cpp`](Part-A/04_cylinder_and_parallelepiped.cpp) |
| 05 | Create a 3D Sierpinski Gasket | 01/10/2026 | [`Part-A/05_3d_sierpinski_gasket.cpp`](Part-A/05_3d_sierpinski_gasket.cpp) |
| 06 | Approximate a 3D Sphere | 01/10/2026 | [`Part-A/06_approximate_3d_sphere.cpp`](Part-A/06_approximate_3d_sphere.cpp) |
| 07 | Scan-Line Area Filling Algorithm | 08/10/2026 | [`Part-A/07_scanline_area_filling.cpp`](Part-A/07_scanline_area_filling.cpp) |
| 08 | Line Clipping : Cohen - Sutherland | 08/10/2026 | [`Part-A/08_line_clipping_cohen_sutherland.cpp`](Part-A/08_line_clipping_cohen_sutherland.cpp) |
| 09 | Line Clipping : Liang - Barsky | 15/10/2026 | [`Part-A/09_line_clipping_liang_barsky.cpp`](Part-A/09_line_clipping_liang_barsky.cpp) |
| 10 | Polygon Clipping : Cohen-Hodgeman | 21/10/2026 | [`Part-A/10_polygon_clipping_cohen_hodgeman.cpp`](Part-A/10_polygon_clipping_cohen_hodgeman.cpp) |
| 11 | House Rotation and Reflection | 28/10/2026 | [`Part-A/11_house_rotation_and_reflection.cpp`](Part-A/11_house_rotation_and_reflection.cpp) |
| 12 | Color Cube Spinning | 04/11/2026 | [`Part-A/12_color_cube_spinning.cpp`](Part-A/12_color_cube_spinning.cpp) |

## Prerequisites

### Ubuntu / Debian Linux
```bash
sudo apt update
sudo apt install g++ freeglut3-dev libglu1-mesa-dev mesa-common-dev
```

### Windows (MinGW / Code::Blocks / Visual Studio)
Install FreeGLUT and link against `-lfreeglut -lglu32 -lopengl32`.

## How to Compile & Run

### Using `make` (Linux)
```bash
# Build all 12 programs into build/
make

# Run a specific program (e.g., Program 01)
./build/01_bresenham_line_drawing

# Clean compiled binaries
make clean
```

### Compiling Individually
```bash
g++ Part-A/01_bresenham_line_drawing.cpp -lglut -lGLU -lGL -o 01_bresenham_line_drawing
./01_bresenham_line_drawing
```

## Part-B: Virtual Reality (Practice & Case Study)

Practice exercises using VR tools (Unity 3D, Unreal Engine, or Blender):
1. Create virtual objects (cube, sphere, cylinder) and apply realistic materials.
2. Simulate object movement using translation, rotation, and scaling via transformation matrices.
3. Simulate collision detection between two objects and apply reactions (bounce, stop, change color).
4. Open-ended VR case study / mini-project.
