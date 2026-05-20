# SecureVault - File Encryption & Security System

SecureVault is a complete terminal-based File Encryption & Security System written in pure C language. It is designed as a professional academic course project demonstrating modular programming, file handling, pointers, structures, and problem-solving abilities.

## Project Structure

The project is divided into several independent modules:
- `auth.c / auth.h`: User authentication, registration, login limiter, and strong password validation.
- `encrypt.c / encrypt.h`: Core XOR encryption and decryption engine with progress bars.
- `vault.c / vault.h`: Secure file storage, metadata tracking, and vault management.
- `logs.c / logs.h`: Activity logging with timestamps to track user events.
- `integrity.c / integrity.h`: File integrity checker using a basic checksum algorithm.
- `utils.c / utils.h`: UI components, secure input handling, and password masking.
- `main.c`: The main entry point integrating all modules.

## Features

- **User Authentication**: Secure registration and login. Passwords must be at least 8 characters long and contain uppercase, lowercase, numbers, and special characters. Input is masked (`*`) during typing.
- **XOR File Encryption**: Files are encrypted byte-by-byte using an XOR cipher with a user-provided string key. It supports both text and binary files.
- **Secure Vault**: Encrypted files are stored in a dedicated `vault/` directory with randomized names. The original filename and metadata are stored in a binary metadata file (`vault_meta.dat`).
- **File Integrity Verification**: When an encrypted file is stored, a checksum is generated. Users can verify if the file has been tampered with or modified.
- **Activity Logs**: All significant actions (login, encryption, decryption, deletion) are recorded in `logs.txt` with timestamps.

## Compilation Instructions

The project uses only standard C libraries and is compiled using GCC. Ensure you have GCC installed (e.g., via MinGW on Windows).

To compile the application, navigate to the project directory and run:

```bash
gcc main.c auth.c encrypt.c vault.c logs.c integrity.c utils.c -o SecureVault.exe
```

## How to Run

After compilation, run the executable:

```bash
./SecureVault.exe
```

## Algorithms Used

1. **XOR Encryption (Symmetric)**: The encryption module reads the input file byte-by-byte. Each byte is XORed with the corresponding character of the key (wrapping around the key length). The resulting byte is written to the output file. Decryption uses the exact same process since XOR is its own inverse.
2. **Checksum Integrity**: A simple 32-bit cumulative hash is used to check file integrity. It reads the file byte-by-byte, combining an arithmetic addition (modulo `0xFFFFFFFF`) with a bitwise XOR to generate a checksum representing the file's content.

## Data Structures Used

1. **`User` Structure**: Used to define a user with a `username` and `password`. Stored sequentially in `users.dat`.
2. **`VaultFile` Structure**: Stores the metadata for files added to the vault, including the `original_name`, the `encrypted_name`, the `owner`, the `checksum`, and a `timestamp`. Stored sequentially in `vault_meta.dat`.
