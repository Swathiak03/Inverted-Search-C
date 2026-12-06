# Inverted-Search-C

## 📌 Project Overview

The Inverted Search project is developed using C programming and Data Structures. It creates an inverted index of words from multiple text files using a hash table and linked lists.

The application maintains each unique word along with the filenames in which it appears and its occurrence count in each file. This makes word searching faster and more efficient without repeatedly scanning the original files.

## ✨ Features

- **File Validation** – Checks command-line arguments, file extensions, file availability, file contents, and duplicate filenames.
- **Database Creation** – Builds an inverted index by extracting words from multiple text files.
- **Database Display** – Displays indexed words along with their filenames and occurrence counts.
- **Word Search** – Searches for a specific word and shows its occurrence details across files.
- **Database Saving** – Stores the created database in a backup file.
- **Database Updating** – Restores database information from a backup file and incorporates new input files.
- **Hash Table Implementation** – Uses a hash table with 27 indices to organize and access words efficiently.
- **Linked List Management** – Uses linked lists to maintain word details, filenames, and occurrence counts.

## 🛠️ Data Structures Used

- Hash Table
- Singly Linked Lists
- Structures
- Dynamic Memory Allocation

## ⚙️ How It Works

1. Accepts multiple text files through command-line arguments and validates them.
2. Maintains a list of valid input files.
3. Reads the contents of the files and creates an inverted index.
4. Uses a hash table to organize words and linked lists to store their associated details.
5. Records the filenames and number of occurrences of each word.
6. Provides menu-driven options to create, display, search, save, and update the database.

## ▶️ Compilation

Compile the project using the Makefile:

```bash
make
```

## 🚀 Execution

Run the executable by passing the input text files as command-line arguments:

```bash
./a.out file1.txt file2.txt file3.txt file4.txt
```

## 📋 Menu Options

```text
1. Create Database
2. Display Database
3. Search
4. Save Database
5. Update Database
6. Exit
```

## 📄 Sample Input Files

The project accepts multiple text files as input.

```text
file1.txt
file2.txt
file3.txt
file4.txt
```

## 🎓 Concepts Learned

- Implementation of Hash Tables and Linked Lists
- Efficient Word Searching using Inverted Indexing
- File Handling and Backup Management
- Dynamic Memory Allocation
- Command-Line Argument Processing and Validation
- Database Creation, Storage, and Updating
- Modular Programming using Multiple C Files
- Compilation using Makefile
