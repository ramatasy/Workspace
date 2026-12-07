# Workspace

### Personal Productivity & Organization

Workspace is a cross-platform desktop application designed to bring task management, project planning, routines and personal organization together in one place.

Developed alongside my computer science studies, Workspace is a personal software project built with C++ and Qt, with ChatGPT serving as a programming tutor, learning resource and development assistant throughout the process.

The project was created to gain practical experience in software development beyond university coursework while building an application that I could use in my everyday life.

**Version:** 1.0  
**Language:** C++17  
**Framework:** Qt 6  
**Build System:** CMake  
**Tested Platforms:** Windows and Ubuntu (WSL)

---

## Application Preview

### Dashboard

A centralized overview of daily tasks, priorities, upcoming deadlines and personal productivity.

![Dashboard](screenshots/DashboardPage-example.png)

- Daily task and deadline statistics
- Today's focus tasks
- Project progress visualization
- Daily and weekly productivity overview
- Quick creation of tasks, events, projects and habits

### Planner

A dedicated space for organizing everyday responsibilities and maintaining routines.

![Planner](screenshots/PlannerPage-example.png)

- Task management with categories, priorities and deadlines
- Interactive monthly calendar
- Event management
- Quick notes
- Weekly habit tracking

### Projects

An environment for managing larger goals, organizing related tasks and tracking progress.

![Projects](screenshots/ProjectsPage-example.png)

- Project creation and management
- Assignment of new and existing tasks
- Automatic progress calculation
- Integrated 25-minute focus timer

### Workspace Assistant

A lightweight, rule-based productivity assistant integrated directly into the application.

![Workspace Assistant](screenshots/ProjectsPage-WorkspaceAssistant.png)

The assistant provides suggested actions and supports commands for interacting with application data. It operates locally without external AI services or API keys.

### Additional Features

- Customizable favorite website shortcuts
- Persistent local data storage
- Minimalistic and consistent interface
- Embedded graphical resources
- Offline core functionality

---

## Clean Start

Workspace starts with an empty workspace when opened with a fresh user configuration, allowing users to organize the application according to their individual needs.

The following screenshots show the native Windows version.

### Dashboard

![Empty Dashboard](screenshots/DashboardPage-clear.png)

### Planner

![Empty Planner](screenshots/PlannerPage-clear.png)

### Projects

![Empty Projects](screenshots/ProjectsPage-clear.png)

---

## Technologies

| Technology | Application |
|---|---|
| C++17 | Object-oriented programming and application logic |
| Qt 6 Widgets | Graphical user interface |
| Qt Signals & Slots | Event-driven communication |
| Qt Style Sheets | User interface design |
| Qt Resource System | Embedded icons and resources |
| Qt SVG | Vector graphics support |
| QSettings | Persistent local data storage |
| QTimer | Focus timer |
| CMake | Cross-platform build configuration |

---

## Software Architecture

Workspace is organized into separate classes and components to keep the application modular and maintainable.

The architecture separates the graphical user interface, data models, manager classes and data persistence.

- **Pages:** Dashboard, Planner and Projects
- **Models:** Tasks, events, habits, notes and projects
- **Managers:** Management and modification of application data
- **Persistence:** Local storage and restoration of application data
- **Widgets:** Reusable graphical and functional components

Shared manager instances and Qt's Signals and Slots mechanism allow changes to be reflected across different parts of the application.

### Project Structure

    Workspace/
    ├── assets/
    │   └── icons/
    ├── screenshots/
    ├── src/
    │   ├── components/
    │   ├── models/
    │   ├── pages/
    │   ├── persistence/
    │   ├── widgets/
    │   ├── FavoriteDialog.cpp
    │   ├── FavoriteDialog.h
    │   ├── MainWindow.cpp
    │   ├── MainWindow.h
    │   ├── Sidebar.cpp
    │   ├── Sidebar.h
    │   └── main.cpp
    ├── app.rc
    ├── resources.qrc
    ├── CMakeLists.txt
    └── README.md

---

## Development Process & AI Assistance

Workspace was developed as a personal learning project alongside my computer science studies.

My primary goal was not only to create a functional application, but also to develop a deeper understanding of C++, object-oriented programming, software architecture and graphical user interfaces through practical experience.

The concept, feature requirements, visual direction and overall development decisions were defined by me.

Throughout the development process, ChatGPT was used as a programming tutor and development assistant. This included:

- Explaining unfamiliar programming concepts and Qt functionality
- Providing guidance during implementation
- Reviewing and discussing my code
- Identifying errors and supporting debugging
- Generating and refactoring selected parts of the implementation
- Assisting with interface improvements and platform compatibility
- Supporting the build and deployment process

The extent of AI assistance varied throughout the project. During certain phases, particularly the later refinement of larger interface components and the resolution of technical issues, AI assistance became more extensive.

Workspace is therefore an AI-assisted personal software project rather than an entirely unaided implementation.

The project reflects my practical learning journey, my development decisions and the experience I gained while working with a larger interconnected codebase.

---

## Learning Outcomes

Through the development of Workspace, I gained practical experience in:

- Object-oriented programming with C++
- Working with interconnected classes and components
- Separating interface logic from data management
- Event-driven programming with Qt
- Developing and styling graphical user interfaces
- Implementing persistent application data
- Debugging and maintaining existing code
- Understanding platform-specific differences
- Building and distributing desktop applications

Workspace represents an important step in my development as a computer science student and provides a foundation for further independent programming practice.

---

## Privacy & Data Storage

Workspace is designed as a local desktop application.

- Application data is stored locally.
- No online account is required.
- No external database or cloud service is required.
- Core application features work without an internet connection.
- Data is not automatically synchronized between devices.
- The integrated Workspace Assistant does not communicate with external AI services.

Personal application data is not included in the intended public source code distribution.

---

## Platform Compatibility

| Platform | Status |
|---|---|
| Windows x64 | Built and locally tested |
| Ubuntu (WSL) | Built and tested |
| Native Linux desktop | Not separately tested |
| macOS | Not yet tested |
| Android / iOS | Not supported |
| Web browsers | Not supported |

Workspace uses a shared, cross-platform source code base. Graphical resources are embedded directly into the application through the Qt Resource System.

---

## Installation & Getting Started

Workspace can either be launched using the packaged Windows application or built directly from the source code.

### Option 1 — Run Workspace on Windows

**Recommended for users who simply want to try the application.**

No programming knowledge, development environment or separate Qt installation is required.

#### Step 1: Download

Once the Windows release has been published, open the Releases section of this GitHub repository and download:

    Workspace_v1.0_Windows.zip

#### Step 2: Extract the archive

Right-click the downloaded ZIP file and select **Extract All**.

Extract the complete archive to a location of your choice.

#### Step 3: Launch Workspace

Open the extracted folder and double-click:

    Workspace.exe

Keep the executable and all accompanying libraries and folders together. Moving only the executable may prevent the application from starting.

#### Step 4: Start using Workspace

The application is ready to use.

You can create your first tasks, projects, events, notes and habits directly within the application. Your entries are stored locally and remain available after restarting Workspace.

**Windows security notice:** Workspace is currently not digitally signed. Depending on your Windows security configuration, the system may display a warning or block the application from starting.

---

### Option 2 — Build Workspace from Source on Windows

**Recommended for developers who want to inspect, modify or compile the source code themselves.**

#### Requirements

- Windows x64
- C++17-compatible compiler
- Qt 6 with Widgets and SVG support
- CMake
- Ninja
- MinGW compatible with the installed Qt version

#### Step 1: Download the source code

Download the source code from this GitHub repository and extract it.

Open a terminal in the project directory containing `CMakeLists.txt`.

#### Step 2: Configure the build

    cmake -S . -B build-windows -G Ninja -DCMAKE_BUILD_TYPE=Release

If CMake cannot automatically locate Qt or the compiler, specify their installation paths explicitly.

For example, using Qt 6.12.0 and MinGW 13.1.0:

    cmake -S . -B build-windows -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="C:/Qt/6.12.0/mingw_64" -DCMAKE_CXX_COMPILER="C:/Qt/Tools/mingw1310_64/bin/g++.exe"

Adjust these paths according to your local Qt installation.

#### Step 3: Compile Workspace

    cmake --build build-windows

#### Step 4: Launch the application

    .\build-windows\Workspace.exe

The Qt and compiler runtime libraries must be available in the system PATH or deployed alongside the executable.

#### Optional: Create a standalone Windows release

Create a separate release directory:

    New-Item -ItemType Directory -Force Workspace_v1.0

Copy the executable:

    Copy-Item .\build-windows\Workspace.exe .\Workspace_v1.0\

Collect the required Qt libraries and plugins:

    windeployqt --release --compiler-runtime .\Workspace_v1.0\Workspace.exe

The resulting folder contains the packaged Windows application and its runtime dependencies.

---

### Option 3 — Build Workspace on Ubuntu / Linux

Workspace has been successfully built and tested under Ubuntu using Windows Subsystem for Linux (WSL).

#### Step 1: Install the required dependencies

Open a terminal and execute:

    sudo apt update
    sudo apt install build-essential cmake qt6-base-dev qt6-svg-dev

#### Step 2: Download the source code

Download and extract the source code from this repository.

Navigate to the project directory containing `CMakeLists.txt`.

#### Step 3: Configure the build

    cmake -S . -B build-linux -DCMAKE_BUILD_TYPE=Release

#### Step 4: Compile Workspace

    cmake --build build-linux

#### Step 5: Launch the application

    ./build-linux/Workspace

A graphical desktop environment or WSL with graphical application support is required to display the application.

The Linux build uses the same source code as the Windows version.

---

## Project Status

**Workspace v1.0 — Feature Complete**

The first version of Workspace has been successfully built and tested under Windows and Ubuntu WSL.

The current version focuses on a complete and functional desktop productivity environment.

Remaining verification and potential future improvements include:

- Testing the packaged Windows application on additional devices
- Native Linux desktop testing
- macOS compatibility testing
- Automated testing
- Digital signing for Windows distribution

---

## Author

**Ramata**

Computer Science Student  
FH Aachen – University of Applied Sciences

Personal Software Development & Learning Project