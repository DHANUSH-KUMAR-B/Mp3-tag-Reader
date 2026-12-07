# MP3 Tag Reader & Editor using C

## 📌 Project Overview

MP3 Tag Reader & Editor is a command-line application developed using C programming. It allows users to view and modify metadata information stored in MP3 audio files.

The application uses command-line arguments to perform viewing and editing operations on MP3 tags.

## ✨ Features

- View MP3 file metadata.
- Edit song title.
- Modify artist name.
- Update album information.
- Change release year.
- Modify genre information.
- Perform operations through command-line arguments.

## 🛠️ Technologies & Concepts Used

- C Programming
- File Handling
- Command Line Arguments (argc and argv)
- String Handling
- Structures
- Pointers
- ID3 Tag Processing

## ⚙️ Compilation

Compile the source files using GCC:

```bash
gcc *.c -o mp3reader
```

## ▶️ Usage

### 1. View MP3 Details

```bash
./mp3reader -v song.mp3
```

### 2. Edit MP3 Details

**Edit Title:**
```bash
./mp3reader -e -t "New Title" song.mp3
```

**Edit Artist:**
```bash
./mp3reader -e -a "Artist Name" song.mp3
```

**Edit Album:**
```bash
./mp3reader -e -A "Album Name" song.mp3
```

**Edit Year:**
```bash
./mp3reader -e -y 2026 song.mp3
```

**Edit Genre:**
```bash
./mp3reader -e -g "Rock" song.mp3
```

## 📚 Concepts Learned

- Handling command-line arguments using argc and argv.
- Reading and modifying MP3 metadata.
- File operations in C.
- Working with structures and pointers.
- String comparison and manipulation.
- Organizing a C project using header and source files.

## 🎯 Project Objective

The objective of this project is to gain practical experience in C programming, especially file handling, command-line argument processing, and working with MP3 metadata.

## 👨‍💻 Author

**Dhanush Kumar B**

GitHub: https://github.com/DHANUSH-KUMAR-B

LinkedIn: https://www.linkedin.com/in/dhanush-kumar-b-bb3361364/
