# 3D Raytracer

A 3D renderer with real-time raytracing capabilities built using raylib.

## Features

- Real-time 3D rendering with optional raytracing
- Multiple material types: Lambertian, Metallic, Transparent
- Shape primitives: Sphere, Cube
- Interactive camera controls
- Object placement and selection

## Prerequisites

- Visual Studio Code
- GCC compiler (MinGW-w64)
- raylib library

## Installing raylib (Windows)

1. Go to [https://www.raylib.com/](https://www.raylib.com/)
2. Click on the **Download** button
3. Download the **Windows Installer** (`raylib_installer_vX.X.mingw.exe`)
4. Run the installer and follow the installation steps
5. Choose the default installation path (`C:\raylib`)
6. The installer will set up raylib with MinGW-w64 compiler included

## Installing raylib (Linux)

```bash
sudo apt install libraylib-dev
```


## Running the Project

1. Open the project folder in Visual Studio Code
2. Ensure you have the C/C++ extension installed
3. Press **F5** to build and run the project

## Controls

| Key/Input | Action |
|-----------|--------|
| WASD | Move camera |
| Space | Move up |
| Ctrl | Move down |
| Right Mouse | Rotate camera |
| Shift + Mouse | Free rotation |
| Left Click | Place object |
| Middle Click | Select object |
| Delete | Delete selected object |
| T | Toggle raytracing |
| 1 | Select Lambertian material |
| 2 | Select Metallic material |
| 3 | Select Transparent material |
| Q | Select Sphere shape |
| E | Select Cube shape |
