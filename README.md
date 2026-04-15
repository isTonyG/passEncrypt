# passEncrypt

`passEncrypt` is a command-line password vault project written in C.  
It allows a user to generate or load a key file, store credentials in a vault file, list saved entries, retrieve saved entries, and delete entries.

> This project was built as an educational C programming project to practice file I/O, string handling, program structure, and encryption-related concepts.  
> It is **not intended to be a production-ready password manager**.

---

## Features

- Generate a key file when one is missing
- Load an existing key from a file
- Add a new entry with:
  - site name
  - username
  - password
- List all stored site names
- Retrieve credentials for a selected site
- Delete an entry from the vault
- Store encrypted username and password data in a text file

---

## Concepts Practiced

- C programming
- Command-line arguments
- File I/O
- Fixed-size buffers
- Menu-driven CLI design
- String parsing
- Hex encoding and decoding
- Basic encryption workflow concepts

---

## How It Works

The program uses:

- a **vault file** to store saved entries
- a **key file** to load the master key
- a menu-driven command-line interface to manage credentials

Each entry is stored in the vault file using this format:

site_name|iv|encrypted_username_hex|encrypted_password_hex

### Adding an Entry

When adding an entry, the program:

1. reads the site name, username, and password from the user
2. generates an IV
3. encrypts the username and password
4. converts the encrypted data into hexadecimal
5. writes the formatted entry to the vault file

### Retrieving an Entry

When retrieving an entry, the program:

1. displays the saved site names
2. lets the user choose a site by number
3. reads the matching line from the vault file
4. converts the stored hexadecimal data back into bytes
5. decrypts and displays the username and password

---

## Build

Compile the program with:

```bash
gcc -std=c11 passEncrypt.c -o passEncrypt
```

A stricter compile command is recommended:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic passEncrypt.c -o passEncrypt
```

---

## Program Arguments

The program supports **2 valid argument cases**.

### Case 1: Run with a vault file and a key file

Use this when you already have a key file and want to start the vault normally.

```bash
./passEncrypt vault.txt key.txt
```

#### Arguments
- `vault.txt` → the file where encrypted entries are stored
- `key.txt` → the file containing the master key

This starts the program normally and loads the key file.

---

### Case 2: Run with only a vault file

Use this when you do **not** have a key file yet and want the program to offer to generate one.

```bash
./passEncrypt vault.txt
```

The program will ask:

Do you need to generate a key? [y/n]

- If you enter `y`, the program generates `key.txt` and exits
- If you enter `n`, the program exits and asks you to rerun with a key file

---

## Invalid Usage

If you run the program with no arguments:

```bash
./passEncrypt
```

the program prints an error because it expects at least a vault file.

If you run it with too many arguments, it also prints an error.

## Expected valid formats:

```bash
./passEncrypt vault.txt
./passEncrypt vault.txt key.txt
```

---

## Example Workflow

### 1. Compile the program

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic passEncrypt.c -o passEncrypt
```

### 2. Generate a key if you do not have one yet

```bash
./passEncrypt vault.txt
```

If prompted, enter: y

The program generates a `key.txt` file and exits.

### 3. Run the program with the vault and key

```bash
./passEncrypt vault.txt key.txt
```

### 4. Add an entry

Choose: 1

Then enter:
- the site name
- the username
- the password

### 5. List saved sites

Choose: 3

### 6. Retrieve an entry

Choose: 2

Then select the number of the site you want to retrieve.

### 7. Delete an entry

Choose: 4

Then select the number of the site you want to remove.

---

## Program Menu

After startup, the program shows this menu:

0. Exit
1. Add Entry
2. Retrieve Entry
3. List Sites
4. Delete Entry

---

## Example Vault Entry

A stored vault line looks like this:

gmail|A1B2C3D4E5F60718293A4B5C6D7E8F90|8A34F1...|91BC22...

This represents:

- the site name
- the IV in hexadecimal
- the encrypted username in hexadecimal
- the encrypted password in hexadecimal

---

## Project Purpose

This project was created to strengthen understanding of:

- larger multi-function C programs
- program flow from `main()` into separate features
- reading and writing text files
- storing structured data in a simple file format
- converting between bytes and hexadecimal strings
- basic credential-management logic

---

## Current Limitations

This project currently has a few important limitations:

- It uses a **custom XOR-based encryption approach**, which is useful for learning but should **not** be considered secure for real-world password storage
- Passwords are visible while being typed
- The program uses fixed-size buffers, so input length is limited
- Vault parsing assumes the file is well-formed
- The entire program is currently contained in a single `.c` file
- Error handling can still be improved in some edge cases

---

## Future Improvements

Possible future upgrades include:

- Replace the custom encryption logic with a standard cryptographic library
- Hide password input while typing
- Split the program into multiple `.c` and `.h` files
- Add automated tests
- Improve malformed-file detection
- Add an update or edit entry feature
- Add search by site name
- Improve portability and random-byte generation across platforms

---

## Author

Antonio Gonzalez
