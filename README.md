<div align="center">

#  Binary LMS · TripleA

**A terminal-based learning management system for admins, professors, and students**

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![Interface](https://img.shields.io/badge/Interface-CLI-6246C7?style=flat-square)
![Storage](https://img.shields.io/badge/Storage-Text_files-087F73?style=flat-square)

[Quick start](#quick-start) · [First sign-in](#first-sign-in) · [Demo](#try-a-complete-workflow) · [Project guide](#project-guide) · [Team](#team)

</div>

Binary LMS follows a course from setup through final grading. An admin defines the course and opens a class, a student registers, and the assigned professor records a grade. Students can then see how that grade affects their weighted GPA.

## What each role can do

| Role | Menu actions |
| :--- | :--- |
| **Admin** | Manage user accounts, courses, and classes. Review GPAs and the top three students. |
| **Professor** | View assigned classes and rosters, add or revise final grades, and see the top three students. |
| **Student** | Browse available classes, register, review enrolled classes, check grades and GPA, and see the top three students. |

## Quick start

Install Git and a C++17 compiler. The commands below use GCC (`g++`). No database server is required. The build commands skip the temporary editor file `src/tempCodeRunnerFile.cpp`.

```sh
git clone https://github.com/BinarySquad-edu/Binary-LMS-TripleA.git
cd Binary-LMS-TripleA
```

### Windows · PowerShell

With MinGW-w64 on your PATH, run these commands from the repository root.

```powershell
$files = (Get-ChildItem .\src\*.cpp -Exclude tempCodeRunnerFile.cpp).FullName
g++ -std=c++17 -Iinclude main.cpp $files -o BinaryLMS.exe
if ($LASTEXITCODE -eq 0) { .\BinaryLMS.exe }
```

<details>
<summary><strong>Linux · Bash</strong></summary>

The repository stores `include/user.h` in lowercase, while the source includes `User.h`. On a case-sensitive filesystem, the first command creates a local alias for the header.

```bash
[ -e include/User.h ] || ln -s user.h include/User.h
g++ -std=c++17 -Iinclude main.cpp $(find src -maxdepth 1 -name "*.cpp" ! -name tempCodeRunnerFile.cpp) -o BinaryLMS
./BinaryLMS
```

You may see `cls: not found` between menus. [Utils.cpp](src/Utils.cpp) calls the Windows screen-clearing command. The menus still work, but previous output stays visible.

</details>

## First sign-in

Choose **1. Sign In** and enter the employee or student ID and password of an active account. The program opens the menu for that account’s role.

> [!IMPORTANT]
> The repository includes populated data files. The program creates the default admin (`admin` / `admin123`) only when `data/users.txt` is missing or empty. To try the default login without changing the bundled records, run the compiled program from a fresh directory containing an empty `data/` folder.

For example, from the repository root in PowerShell, start a separate demo session.

```powershell
$demo = Join-Path $env:TEMP ([guid]::NewGuid().ToString())
New-Item -ItemType Directory -Path "$demo\data" -Force | Out-Null
$exe = (Resolve-Path .\BinaryLMS.exe).Path
Push-Location $demo
try { & $exe } finally { Pop-Location }
```

The demo records remain in `$demo\data`. The program resolves all data paths relative to the **working directory**.

## Try a complete workflow

1. **Admin** — Open **Manage Users** and create a professor and a student. Keep their IDs and passwords for the next steps.
2. **Admin** — Add a three-unit course under **Manage Courses**. Open **Manage Classes** and assign a class for that course to the professor.
3. **Restart the program** in the same working directory. The login list loads at startup, so new accounts become available after a restart. In the PowerShell demo, repeat only the last two lines of the demo block.
4. **Student** — Use **View Available Classes**, then **Course Registration**. Check **View My Classes** and log out.
5. **Professor** — Confirm the student appears in **View Class Student List**. Use **Add/Edit Final Grades** to enter a score of 18 and log out.
6. **Student** — Open **View My Grades and GPA**. With this single graded class, the GPA should be **18.00**.

### How GPA works

[The GPA calculation](src/GpaRanking.cpp) weights each score by the course units. It skips inactive enrollments and classes without a recorded grade. A recorded zero counts toward the average.

| Course | Units | Grade out of 20 | Weighted points |
| :--- | ---: | ---: | ---: |
| Programming | 3 | 18 | 54 |
| Logic Circuits | 2 | 15 | 30 |
| Computer Lab | 1 | Pending | Excluded |

**GPA = (54 + 30) / (3 + 2) = 16.80**. The lab contributes no units until a grade is recorded.

## Project guide

| Location | Responsibility |
| :--- | :--- |
| [main.cpp](main.cpp) | Initializes files, loads accounts, and routes users to their menus |
| [include/](include/) | Data types and function declarations |
| [Auth.cpp](src/Auth.cpp) | Checks credentials and account status |
| [Admin](src/AdminMenu.cpp) · [Professor](src/ProfessorMenu.cpp) · [Student](src/StudentMenu.cpp) | Role-specific menu actions |
| [FileManager.cpp](src/FileManager.cpp) | Reads and writes records in [data/](data/) |
| [GpaRanking.cpp](src/GpaRanking.cpp) | Calculates weighted GPAs and ranks students |

A **course** defines the subject and units. A **class** is an offering of that course taught by a professor. Enrollments and grades refer to a specific class.

```mermaid
flowchart TD
    C[Course] --> K[Class]
    P[Professor] --> K
    K --> E[Enrollment]
    S[Student] --> E
    E --> G[Final grade]
    G --> R[Weighted GPA]
    C -->|Units| R
```

The five files in `data/` store accounts (`users.txt`), subjects (`courses.txt`), offerings (`classes.txt`), registrations (`enrollments.txt`), and scores (`grades.txt`). Keep them together when backing up a session.

> [!WARNING]
> Passwords are stored in plain text. Use fictional records and disposable passwords for demos. Keep personal information and real credentials out of commits.

---

## Team

| Contributor | Primary responsibility |
| --- | --- |
| [Abolfazl Ilka](https://github.com/Abolfazlilka) | Data models, file storage and retrieval (`FileManager`), record IDs, user management, and documentation |
| [Amir Hossein Ahmadi](https://github.com/amirROOX2) | Authentication (`Auth`), admin tools, user and course management, class management, and input validation |
| [Aaliye Abdoli](https://github.com/AaliyeAbdoli) | Student and professor menus, registration, grade entry, weighted GPA, and top-three rankings (`GpaRanking`) |

All three contributors worked on menu integration and debugging.
