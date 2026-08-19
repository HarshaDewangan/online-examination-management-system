# Secure Online Examination Management System (C++)

A highly secure, robust, and professional console-based **Online Examination Management System** written in modern C++ (C++17). This project is designed specifically for academic evaluation environments where **anti-cheating mechanisms** and strict security compliance are paramount. It is structure-ready to be uploaded directly to your GitHub repository or showcased on a professional resume.

---

## 🌟 Key Features

### 1. 🛡️ Resume-Ready Proctoring & Anti-Cheat Suite
* **Active Window Focus Loss Detection (Windows API)**: Detects in real-time if a student clicks outside the console, switches tabs, or opens a web browser to look up answers. Tracks violations and warns the user.
* **Auto-Disqualification System**: Configurable limit (default: 3 violations). Exceeding this limit immediately terminates the exam session, grades it as **0.00%**, marks the student as `Disqualified-Cheated`, and permanently flags the student in administrative reports.
* **Randomized Question Order**: Shuffles the question order for each student so no two adjacent students see the same questions at the same time.
* **Option Shuffling**: Randomizes answer options (A, B, C, D) dynamically per student. Shuffled indices are mapped back to original indices for 100% accurate grading.
* **No-Backtrack Control**: Prevents students from navigating back to modify previous answers.
* **Proctor Activity Logging**: Stores exact timestamps and descriptions of focus loss incidents in a secure `cheating_logs.txt` database.

### 2. 👥 Role-Based Authentication & Session Security
* **Administrator Privileges**: Full control over exam creation, user records, deleting configurations, viewing results, reviewing detailed proctoring logs, and analyzing platform feedback.
* **Student Access**: Restricted console to take scheduled exams, view personalized academic grade history, read testing guidelines, and leave star-rated platform reviews.
* **Password Hashing**: Implements a secure DJB2 hash representation for local account password verification.

### 3. 📅 Date & Time Schedule Verifier
* Exams are bound to precise scheduled windows (`YYYY-MM-DD HH:MM`). Students are blocked from starting an exam unless the current system time falls within the active start and end boundaries.
* Automatic real-time countdown limits are computed and enforced during testing.

### 4. 🗃️ Lightweight Data Persistence (Zero-Dependency)
* Leverages custom, robust string-escaping and tokenization structures. No external DLLs or complex DB packages are required, ensuring compilation works out of the box. Data is written to local text files inside the `data/` directory.

---

## 🏗️ Project Architecture

```text
online_exam_system/
├── CMakeLists.txt              # CMake build configuration (C++17)
├── README.md                   # Project documentation
├── include/                    # Header files
│   ├── Models.h                # Core structures (User, Exam, Question, etc.) & Serialization helpers
│   ├── Database.h              # Data storage declarations
│   ├── UIHelper.h              # CLI layout boxes, colors, and masked input routines
│   ├── AuthManager.h           # Registry, session tracking, and hashing declarations
│   ├── AntiCheating.h          # Win32 focus detector and shuffling logic
│   └── ExamManager.h           # Core exam orchestration & scheduling bounds
├── src/                        # Source implementation files
│   ├── main.cpp                # Portal menus and orchestration entry point
│   ├── Database.cpp            # Database routines
│   ├── UIHelper.cpp            # Console layouts & UI helpers
│   ├── AuthManager.cpp         # Authentication routines
│   ├── AntiCheating.cpp        # Security, shuffling, and focus monitoring logic
│   └── ExamManager.cpp         # Exam session lifecycle operations
└── data/                       # Local text databases (auto-created on first run)
    ├── users.txt
    ├── exams.txt
    ├── results.txt
    └── cheating_logs.txt
```

---

## 🚀 How to Compile and Run

### Prerequisites
* A C++ compiler supporting the **C++17** standard (GCC 8+, Clang 6+, or MSVC 2017+).
* **CMake** (v3.10 or newer) installed.

### Build Instructions

#### On Windows (PowerShell or Command Prompt)
1. Clone the project and open the root directory:
   ```cmd
   cd online_exam_system
   ```
2. Create a build directory:
   ```cmd
   mkdir build
   cd build
   ```
3. Generate the build files:
   ```cmd
   cmake ..
   ```
4. Build the executable:
   ```cmd
   cmake --build . --config Release
   ```
5. Run the portal:
   ```cmd
   .\bin\OnlineExamSystem.exe
   ```

---

## 🔑 Default Credentials (Bootstrapping)

On the very first launch, the database will automatically seed a default administrator account and a sample C++ mock exam so you can test the system immediately:

* **Role**: Admin
* **Username**: `admin`
* **Password**: `admin123`

---

## 💻 Screenshots & Demonstration Ideas for Resume
* **Focus Warning Demo**: Place the console window side-by-side with a web browser. Launch the sample exam, click on the web browser, and look back at the console window. Note the warning indicator incrementing!
* **Disqualification Event**: Click outside the window 3 times and note how the console displays a disqualification alert, immediately terminates the exam, and outputs detailed warnings to `data/cheating_logs.txt`.
* **Automatic Exam Seeding**: Shows high-quality engineering and UX practices by automatically providing ready-to-test mock items out of the box.
