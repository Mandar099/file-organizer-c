

# 📂 C File Organizer
> **Fast | Safe | Undo-Ready | Built in Pure C**

![Header Banner](https://capsule-render.vercel.app/api?type=waving&color=auto&height=200&section=header&text=File%20Organizer%20in%20C&fontSize=45&fontColor=ffffff&animation=fadeIn&fontAlignY=38&desc=Automatically%20sort%20your%20messy%20folders%20with%20zero%20risk&descAlignY=55&descSize=18)

[![Language C](https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c&logoColor=white)](https://github.com/Mandar099/file-organizer-c)
[![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey?style=for-the-badge)](https://github.com/Mandar099/file-organizer-c)
[![Dependencies](https://img.shields.io/badge/Dependencies-None-brightgreen?style=for-the-badge)](https://github.com/Mandar099/file-organizer-c)
[![Size](https://img.shields.io/badge/Size-~200KB-informational?style=for-the-badge)](https://github.com/Mandar099/file-organizer-c)
[![License](https://img.shields.io/github/license/Mandar099/file-organizer-c?style=for-the-badge&color=blue)](https://github.com/Mandar099/file-organizer-c)

[![Stars](https://img.shields.io/github/stars/Mandar099/file-organizer-c?style=social)](https://github.com/Mandar099/file-organizer-c/stargazers)
[![Forks](https://img.shields.io/github/forks/Mandar099/file-organizer-c?style=social)](https://github.com/Mandar099/file-organizer-c/network/members)

---

## ✨ Why This Exists?

Tired of scrolling through hundreds of loose files in your Downloads folder?  
**C File Organizer** is a lightning-fast, **100% C** utility that sorts everything into neat, extension-based folders – with built-in dry-run, undo, and source-code protection.
<img width="1917" height="1077" alt="image 1 " src="https://github.com/user-attachments/assets/776c8d94-7a5d-4305-9f70-c1cff69737e0" />
---

## 🚀 Core Features

| Feature | Description |
| :--- | :--- |
| 🔍 **Extension-Based Sorting** | Automatically creates folders (e.g., `.pdf` → `PDF/`, `.jpg` → `Images/`) |
| 🛡️ **Blacklist Protection** | Never moves source files (`.c`), binaries (`.exe`), or logs (`organizer_log.txt`) |
| 🧪 **Dry-Run Preview** | Preview all file movements before making system changes |
| ⏪ **Full Undo System** | Log-based restoration returns files to their exact original locations |
| 💬 **Interactive CLI Loop** | Menu-driven interface allowing multiple operations without auto-exiting |
| 🧠 **Robust Input Handling** | Consumes leftover stdin buffer characters to prevent accidental exits |

---

## 🧪 Live Demo (Dry-Run)

```text
------------------- DRY-RUN MODE -------------------
[WILL MOVE] resume.pdf         -> PDF/resume.pdf
[WILL MOVE] vacation.jpg       -> Images/vacation.jpg
[WILL MOVE] notes.txt          -> TXT/notes.txt
[PROTECTED] main.c             (skipped)
[PROTECTED] organizer_log.txt  (skipped)
----------------------------------------------------
Proceed with actual move? (y/n): _

```


https://github.com/user-attachments/assets/48a9a6f3-3115-47b7-bef2-8815ff788472




---

## ⚙️ How It Works (Under the Hood)

| Mechanism | Implementation Details |
| --- | --- |
| **Directory Traversal** | `opendir()`, `readdir()`, and `closedir()` from `<dirent.h>` |
| **Folder Creation** | `mkdir()` from `<sys/stat.h>` with mode `0777` |
| **Extension Extraction** | `strrchr()` to safely isolate the file extension |
| **Safe Path Building** | `snprintf()` to prevent buffer overflow vulnerabilities |
| **Undo Log Format** | `ORIGINAL_PATH -> TARGET_PATH` written sequentially |
| **Memory Management** | Static memory buffers with zero leaks |

---

## 🔒 Safety Net – Blacklist & Collision Avoidance

* Files with extension `.c` (source code) → **skipped**
* Files with extension `.exe` (compiled binaries) → **skipped**
* File named `organizer_log.txt` → **skipped**
* Destination file already exists → **no overwrite** (operation skipped)

---

## ▶️ Compilation & Usage

### 🛠️ Build (Requires `gcc`)

```bash
git clone [https://github.com/Mandar099/file-organizer-c.git](https://github.com/Mandar099/file-organizer-c.git)
cd file-organizer-c
gcc main.c -o output/main.exe

```

### 🏃 Run

```bash
./output/main.exe

```

Then follow the on-screen menu:

```text
1. Organize a directory
2. Undo last organization
3. Exit

```

---

## 📁 Project Structure

```text
file-organizer-c/
├── output/
│   └── main.exe          # Compiled executable
├── main.c                # Single-file source code
├── organizer_log.txt     # Auto-generated undo log
└── README.md

```

---

## 🌟 Advantages

* **Native Speed**: Compiled C code executing directly at system level.
* **Tiny Footprint**: Executable under ~200 KB; portable from USB drives.
* **Zero External Dependencies**: Pure standard library implementation.
* **Cross-Platform API**: Uses standard POSIX/Windows filesystem calls.

---

## 🚧 Future Roadmap

* [ ] Recursive directory scanning (`-r` flag)
* [ ] Custom category mapping via configuration file
* [ ] Duplicate file detection using MD5/SHA-256 hashes
* [ ] Optional lightweight desktop GUI

---

## 🤝 Contribute

Pull requests, feature suggestions, and bug reports are more than welcome!
Check the Issues tab for open tasks.

<<<<<<< HEAD
<p align="center"> <img src="https://capsule-render.vercel.app/api?type=waving&color=auto&height=150&section=footer&text=Star%20the%20repo%20if%20it%20saved%20you%20time!&fontSize=16&fontColor=ffffff&animation=twinkling" /> </p><p align="center"> <a href="https://github.com/Mandar099/file-organizer-c"> <img src="https://img.shields.io/badge/⭐_Star_on_GitHub-100000?style=for-the-badge&logo=github&logoColor=white&color=black" /> </a> </p> 
=======
<p align="center"> <img src="https://capsule-render.vercel.app/api?type=waving&color=auto&height=150&section=footer&text=Star%20the%20repo%20if%20it%20saved%20you%20time!&fontSize=16&fontColor=ffffff&animation=twinkling" /> </p><p align="center"> <a href="https://github.com/Mandar099/file-organizer-c"> <img src="https://img.shields.io/badge/⭐_Star_on_GitHub-100000?style=for-the-badge&logo=github&logoColor=white&color=black" /> </a> </p> 
>>>>>>> d508d24e640978bb0659a046f7e8c235fcc210b4
