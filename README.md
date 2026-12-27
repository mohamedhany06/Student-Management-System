# Student Management System

A desktop Student Management System developed with **C++17** and **Qt Widgets**. It provides a graphical interface for managing student records while retaining a **Singly Linked List** as the primary in-memory data structure.

The application brings together student record management, searching, filtering, sorting, CSV persistence, sorting visualization, and performance measurement in one desktop interface. It also includes Light and Dark themes.

## Features

### Student Management
- Add student records.
- Update existing student information.
- Delete a selected student.
- Display all records in a table.

### Search and Filtering
- Search by exact student ID.
- Search by partial name.
- Search by GPA and age ranges.
- Filter records using GPA and age ranges.

### Sorting and Analysis
- Sort by name, GPA, age, or ID.
- Choose ascending or descending order.
- Visualize the GPA sorting result.
- Measure Bubble Sort execution time.

### Data Management
- Save records to CSV.
- Load records from CSV.
- Generate random test records.
- Start with the sample dataset in `data/students.csv`.

### Interface
- Qt Widgets desktop GUI.
- Dashboard with student statistics.
- Student records table.
- Light Mode / Dark Mode toggle.

## Technologies

| Component | Technology |
|---|---|
| Programming language | C++ |
| Language standard | C++17 |
| GUI framework | Qt Widgets (Qt 5 or Qt 6) |
| Main data structure | Singly Linked List |
| Data persistence | CSV |
| Build systems | qmake / CMake |

## Project Structure

```text
StudentManagementSystem/
├── core/
│   ├── StudentManager.h
│   └── StudentManager.cpp
├── data/
│   ├── README.txt
│   └── students.csv
├── models/
│   └── Student.h
├── resources/
├── ui/
│   ├── MainWindow.h
│   └── MainWindow.cpp
├── .gitignore
├── CMakeLists.txt
├── StudentManagementSystem.pro
├── main.cpp
└── README.md
```

## Requirements

Before building the application, install:

1. Qt with the **Qt Widgets** module.
2. A C++ compiler compatible with your Qt kit.
   - On Windows, the MinGW kit installed through the Qt installer is a convenient option.
3. CMake 3.16 or later if using the CMake build method.
4. Git if you plan to publish the project on GitHub.

> **Important:** On Windows, use the MinGW compiler that matches your Qt installation. Mixing different MinGW toolchains can cause build or linking errors.

## Build and Run

Choose **one** of the following build methods.

### Option 1: Build with qmake

This is a straightforward option when Qt and its matching MinGW kit are installed.

1. Open the Qt MinGW terminal that matches your installed Qt version.
2. Navigate to the project directory.
3. Run:

```bash
qmake StudentManagementSystem.pro
mingw32-make
```

To launch the application:

```bash
release/StudentManagementSystem.exe
```

If your build configuration produces a Debug executable, use:

```bash
debug/StudentManagementSystem.exe
```

If `qmake` or `mingw32-make` is not recognized, use the matching Qt MinGW terminal or add the Qt and MinGW `bin` directories to your `PATH`.

### Option 2: Build with CMake

Open a terminal configured with your Qt compiler and CMake. Replace the example Qt path with the actual path to your installed Qt kit.

```bash
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/mingw_64"
cmake --build build
```

Run the application:

```bash
build/StudentManagementSystem.exe
```

#### Generate a Code::Blocks project

To generate a Code::Blocks project file using CMake:

```bash
cmake -S . -B build -G "CodeBlocks - MinGW Makefiles" -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/mingw_64"
cmake --build build
```

Then open:

```text
build/StudentManagementSystem.cbp
```

in Code::Blocks.

> Replace `C:/Qt/6.x.x/mingw_64` with your actual Qt installation path. Make sure the CMake generator, compiler, and Qt kit use a compatible toolchain.

## Using Code::Blocks

Code::Blocks can be used to open and edit the source files. However, a regular C++ project does not automatically configure Qt include paths, libraries, or build tools.

Use the CMake Code::Blocks generator above to create a `.cbp` project, or build with qmake from the matching Qt MinGW terminal.

## Data Format

Student records are stored in CSV format using these fields:

```text
ID,Name,Age,GPA,Email,Department,Year
```

A sample dataset is provided at:

```text
data/students.csv
```

The application also provides file dialogs to save to or load from another CSV file.

> **Note:** Loading a CSV file replaces the records currently held in memory. Save any changes you want to keep before loading another file.

## Implementation Notes

- The Singly Linked List is the primary in-memory storage structure.
- The GUI table displays records obtained from the linked list; it is not the primary data store.
- Bubble Sort is implemented by relinking linked-list nodes rather than swapping student data.
- The sorting visualization displays the GPA ordering after the sorting operation.
- Test data generation avoids adding records with duplicate student IDs.

## Publish This Project on GitHub

### 1. Create a repository

1. Sign in to [GitHub](https://github.com/).
2. Select **New repository**.
3. Enter a repository name, for example `Student-Management-System`.
4. Choose Public or Private.
5. Create the repository **without** initializing it with a README, `.gitignore`, or license. Those files are already included in this project.

### 2. Open a terminal in the project folder

The terminal must be in the directory containing `main.cpp`, `CMakeLists.txt`, and `StudentManagementSystem.pro`.

### 3. Initialize Git and push the project

Replace `YOUR_USERNAME` and `YOUR_REPOSITORY` with your GitHub username and repository name:

```bash
git init
git add .
git commit -m "Initial commit: Student Management System GUI"
git branch -M main
git remote add origin https://github.com/YOUR_USERNAME/YOUR_REPOSITORY.git
git push -u origin main
```

### 4. If `origin` is already configured

If Git reports that the remote named `origin` already exists, update its URL:

```bash
git remote set-url origin https://github.com/YOUR_USERNAME/YOUR_REPOSITORY.git
git push -u origin main
```

### 5. Push future updates

After making changes to the project:

```bash
git add .
git commit -m "Describe your changes"
git push
```

GitHub may ask you to authenticate. Complete the browser sign-in or use a supported Git credential manager. GitHub does not accept your account password as an HTTPS Git password.

## Repository Hygiene

- Do not commit generated build folders or executable files.
- The included `.gitignore` excludes common build outputs.
- Keep source code, project configuration, documentation, and the sample CSV dataset in the repository.
- Rebuild the application after changing Qt versions or compiler kits.

## License

No license is currently included. Add a `LICENSE` file if you want to define the terms under which others may use, modify, or distribute this project.
