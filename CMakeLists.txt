cmake_minimum_required(VERSION 3.21)
project(Workspace LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(Qt6 REQUIRED COMPONENTS Widgets Svg)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

add_executable(Workspace
    resources.qrc
    src/main.cpp
    src/MainWindow.cpp
    src/Sidebar.cpp
    src/FavoriteDialog.cpp
    src/pages/DashboardPage.cpp
    src/pages/PlannerPage.cpp
    src/pages/ProjectsPage.cpp
    src/pages/SettingsPage.cpp
    src/models/Task.cpp
    src/models/TaskManager.cpp
    src/models/TaskDialog.cpp
    src/models/Event.cpp
    src/models/EventManager.cpp
    src/models/EventDialog.cpp
    src/widgets/ProgressRing.cpp
    src/models/Habit.cpp
    src/models/HabitManager.cpp
    src/models/HabitDialog.cpp
    src/persistence/DataManager.cpp
    src/models/Note.cpp
    src/models/NoteManager.cpp
    src/models/NoteDialog.cpp
    src/models/Project.cpp
    src/models/ProjectManager.cpp
    src/widgets/WorkspaceAssistant.cpp
    src/models/ProjectDialog.cpp
)

target_link_libraries(Workspace PRIVATE Qt6::Widgets Qt6::Svg)

if(WIN32)
    target_sources(Workspace PRIVATE app.rc)
endif()


if(WIN32)
    set_target_properties(Workspace PROPERTIES WIN32_EXECUTABLE TRUE)
endif()