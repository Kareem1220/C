# BookStore Management System
## Console-Based Library Manager in C

A simple command-line **BookStore Management System** written in C. Books are stored by a 4-digit bin number and price, persisted to a `books.txt` flat file between sessions.

---

## Features

| Operation | Description |
|---|---|
| Add a Book | Register a new book by bin number and price |
| Remove a Book | Delete a book by bin number |
| Search for a Book | Look up a book by bin number |
| Display Books | Print all books with prices |
| Save & Exit | Persist all data to `books.txt` and quit |

---

## How to Compile & Run

```bash
gcc main.c -o bookstore
./bookstore
```

---

## Data Storage

Books are saved to `books.txt` in the same directory:
```
1234 19.990000
5678 34.500000
```
On first run, if no `books.txt` exists, the program starts with an empty store and creates the file on exit (Save & Exit).

---

## Input Validation
- Bin numbers must be 4-digit integers (1000–9999)
- Duplicate bin numbers are rejected
- Prices must be greater than zero
- Invalid (non-numeric) inputs are handled gracefully
