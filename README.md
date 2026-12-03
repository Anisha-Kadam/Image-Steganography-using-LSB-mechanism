# 🕵️‍♂️ Steganography Project in C

This is a terminal-based **Image Steganography System built in C** that allows users to hide and extract secret file data within `.bmp` image files using the **Least Significant Bit (LSB) encoding technique**.

The project performs encoding and decoding operations through a command-line interface. It uses bitwise operations to embed secret information into image bytes while preserving the original BMP header and copying the remaining image data.

## 📌 Project Overview

Traditional methods of securing information, such as encryption, transform the original data into an unreadable format. Steganography provides another approach by hiding the existence of the information itself.

This project implements a simple steganography system that allows users to:

- Embed a secret file into a BMP image.
- Extract hidden information from an encoded BMP image.
- Verify the presence of hidden data using a predefined magic string.
- Recover the original secret file extension and content.

The project focuses on modular programming, file handling, bitwise operations, pointers, structures, and command-line argument validation.

## ⚙️ Tools and Technologies Used

- C Programming Language
- GCC Compiler
- Command-Line Interface (CLI)
- BMP Image Format
- File Handling (`fopen`, `fread`, `fwrite`, `fclose`)
- Bitwise Operations
- Structures and Pointers
- Modular Programming

## 📁 File Modules

```text
Image-Steganography/
│
├── main.c              // Handles command-line arguments and operations
│
├── encode.c            // Implements encoding functionality
├── encode.h            // Encoding structure and function declarations
│
├── decode.c            // Implements decoding functionality
├── decode.h            // Decoding structure and function declarations
│
├── common.h            // Defines common constants and status values
├── types.h             // Defines user-defined data types and status codes
│
├── Makefile            // Build automation (if included)
│
├── beautiful.bmp       // Original source image
├── secret.txt          // Secret file to be encoded
├── stego.bmp           // Output image containing hidden data
└── output.txt          // Example decoded output file
```

## 🧠 Working Principle

The project uses the **Least Significant Bit (LSB)** technique to hide and recover secret data.

Each bit of the secret data is embedded into the least significant bit of an image byte.

The encoding process stores the following information in the image:

1. Magic String (`#*`) – Identifies whether the image contains hidden data.
2. Secret File Extension Size – Stores the length of the original file extension.
3. Secret File Extension – Stores the original file extension.
4. Secret File Size – Stores the size of the secret file.
5. Secret File Data – Stores the actual content of the secret file.

During decoding, the program extracts these details in the same order and reconstructs the original file.

## 🔧 Features

✅ Encode secret files into BMP images.

✅ Decode hidden files from stego images.

✅ Uses a magic string (`#*`) to identify encoded data.

✅ Implements LSB-based bitwise encoding and decoding.

✅ Stores and retrieves the original file extension.

✅ Stores and retrieves the original secret file size.

✅ Validates source image and secret file extensions.

✅ Checks whether the image has sufficient capacity.

✅ Uses modular programming with separate encoding and decoding modules.

✅ Provides default output filenames when optional filenames are not supplied.

**Supported secret file extensions:**
- `.txt`
- `.c`
- `.sh`

## 🗃️ Command-Line Usage

### 1. Compilation

Compile the project using GCC:

```bash
gcc main.c encode.c decode.c -o steganography
```

### 2. Encoding

**Syntax:**

```bash
./steganography -e <source_image.bmp> <secret_file> [stego_image.bmp]
```

**Example:**

```bash
./steganography -e beautiful.bmp secret.txt stego.bmp
```

If the output image name is not specified, the default filename `stego.bmp` is created.

```bash
./steganography -e beautiful.bmp secret.txt
```

### 3. Decoding

**Syntax:**

```bash
./steganography -d <stego_image.bmp> [output_filename]
```

**Example:**

```bash
./steganography -d stego.bmp decoded
```

The extracted file will be saved with its original extension, for example:

```text
decoded.txt
```

If the output filename is not specified, the default filename `output` is used, followed by the recovered extension.

```bash
./steganography -d stego.bmp
```

The extracted file will be saved as:

```text
output.txt
```

## 🧪 Input Validation

✅ Validates the source image filename with `.bmp` extension.

✅ Validates supported secret file extensions (`.txt`, `.c`, `.sh`).

✅ Validates the output image filename during encoding.

✅ Validates the output filename during decoding.

✅ Checks whether the source image has sufficient capacity for the secret data.

✅ Verifies the magic string before decoding.

✅ Checks file-opening and reading operations at important stages.

## 🛠️ Core Operations

### 🔹 Encode

- Reads the source BMP image and secret file.
- Calculates image capacity and secret file size.
- Copies the original BMP header.
- Encodes the magic string into image bytes.
- Encodes the secret file extension size and extension.
- Encodes the original secret file size.
- Embeds the secret file content using LSB manipulation.
- Copies the remaining image data into the output image.
- Generates the final stego image.

### 🔹 Decode

- Opens the encoded BMP image.
- Skips the BMP header.
- Extracts and verifies the magic string.
- Decodes the secret file extension size.
- Extracts the original secret file extension.
- Decodes the secret file size.
- Extracts the hidden secret data.
- Creates an output file using the recovered extension.
- Writes the decoded content into the output file.

## 🔐 Security & Limitations

- Steganography hides the presence of data but does not encrypt its contents.
- The amount of secret data that can be hidden depends on the available image capacity.
- The project currently supports BMP image files.
- Only `.txt`, `.c`, and `.sh` secret file extensions are accepted by the current validation logic.
- No password protection or encryption mechanism is implemented.

## 📈 Future Enhancements

🔒 Integrate encryption for additional data security.

🖼️ Extend support to other image formats such as PNG and JPEG.

🧾 Develop a graphical user interface using GTK or Qt.

🔐 Add password-protected encoding and decoding.

📊 Generate detailed encoding and decoding reports.

📦 Support hiding multiple files using archive compression.

📸 **Sample Terminal Output:**
ENCODING...
<img width="1332" height="822" alt="Screenshot 2026-12-04 013736" src="https://github.com/user-attachments/assets/cb453371-8734-4dc6-9843-8e57121e7fde" />

<img width="1278" height="243" alt="Screenshot 2026-12-04 014156" src="https://github.com/user-attachments/assets/8c1d4741-cfe4-4dbd-9368-41d6826bbb80" />

DECODING...
<img width="1332" height="830" alt="Screenshot 2026-12-04 013851" src="https://github.com/user-attachments/assets/91c997cb-f5dc-463f-95df-57e3dbc81048" />

<img width="1302" height="250" alt="Screenshot 2026-12-04 013906" src="https://github.com/user-attachments/assets/359ae0a2-8f7a-4cbe-bf30-074403c25521" />

## 👤 Author

**Anisha Anil Kadam**

B.Tech – Electronics and Telecommunication Engineering

**GitHub:** https://github.com/Anisha-Kadam

**LinkedIn:** https://www.linkedin.com/in/anisha-kadam-357824244/

---

This project demonstrates the practical application of C programming concepts such as file handling, pointers, structures, bitwise operations, and modular programming through a real-world image steganography system.
