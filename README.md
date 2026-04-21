# Student List — C Programming Assignment

A small C program that manages a list of students through an interactive menu and persists it to a binary file. Written as a university assignment for a "Programming II" course, it exercises the core building blocks of C: structs, pointers, dynamic memory, linked lists, and file I/O.

## Features

Run the program with a data-file path, and pick from the menu:

1. Print all students
2. Print one student by ID
3. Update a student's name by ID
4. Add a student (rejects duplicate IDs)
5. Delete a student by ID
6. Save and exit

On startup the program loads the file if it exists; if not, it starts with an empty list. Saving writes the current list back to the same file.

## Project layout

```
.
├── main.c      # Menu loop, CLI argument handling, user I/O
├── student.h   # Public types and function declarations
└── student.c   # List operations, search/update/delete, persistence
```

## Data model

```c
typedef struct {
    char name[MAXSTRING];
    int  id;
} student;

typedef struct NODE {
    student       data;
    struct NODE*  next;
} node;

typedef struct LIST {
    node* head;
    int   size;
} list;
```

The list is a singly-linked list of `student` records, ordered by insertion (head-insert).

## Public API (student.h)

| Function                                  | Purpose                                              |
| ----------------------------------------- | ---------------------------------------------------- |
| `list* list_create()`                     | Allocate an empty list.                              |
| `node* new_node()`                        | Allocate a node with `next = NULL`.                  |
| `void list_insertfirst(list*, node*)`     | Prepend a node to the list.                          |
| `int addStudent(student, list*)`          | Insert if the ID is new; returns 0 if it already exists. |
| `node* findStudent(int id, list*)`        | Linear search by ID; `NULL` if not found.            |
| `int updateStudent(student, list*)`       | Replace record with matching ID; 1 on success, 0 otherwise. |
| `int deleteStudent(student, list*)`       | Remove node with matching ID; 1 on success, 0 otherwise. |
| `void printstudents(list*)` / `print(student)` | Print the list / a single student.              |
| `list* load(char* filename)`              | Read records from a binary file into a new list.     |
| `void save(char* filename, list*)`        | Serialize the list to a binary file.                 |
| `void printMenu()`                        | Print the menu.                                      |

## Build

### Visual Studio
Open the solution and build.

### Command line (gcc / clang)
```bash
gcc main.c student.c -o students
```

## Run

```bash
./students data.dat
```

The single argument is the data file. If the file does not exist, it will be created on save. Choose option `6` to save and exit — closing the program any other way will lose unsaved changes.

## C concepts demonstrated

- Structs, `typedef`s, and pointer manipulation
- Manual memory management with `malloc` / `free` and `assert` guards
- Singly-linked list: insertion, linear search, deletion (including head-case)
- Separation of interface (`.h`) and implementation (`.c`)
- Binary file I/O with `fread` / `fwrite`, serializing structs field-by-field
- CLI argument parsing via `argc` / `argv`
- Interactive I/O with `scanf` / `getchar`, including input-buffer clearing
- Return-code style error handling (0/1 status, `NULL` for "not found")

