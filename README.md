# LSB-Image-Steganography-in-C
A command-line tool that hides secret files inside images without changing how they look, and allows retrieval only with the correct secret key

# LSB Image Steganography in C

A command-line tool that hides secret files inside BMP images using Least Significant Bit (LSB) steganography without visibly altering the image.  
Decoding is allowed only when the correct magic string (secret key) is present.

---

## 📌 Overview

This project implements LSB Image Steganography in C, supporting both encoding (hiding data) and decoding (extracting data).  
It securely embeds metadata and validates the magic string to ensure only authorized extraction.

The tool can hide `.txt`, `.c`, `.sh` or any other file inside a BMP image while preserving visual appearance.

---

## 🔐 How It Works

### **1️⃣ Encoding (Hiding Data)**

The encoder performs:

- Reading the BMP source image  
- Reading the secret file  
- Capacity validation  
- Embedding the following using LSB:
- Producing a final stego image (`stego.bmp`)

---

### **2️⃣ Decoding (Extracting Data)**

The decoder:

- Reads the stego BMP image  
- Validates the magic string  
- Extracts:
  - Extension size  
  - Extension  
  - Original file size  
  - Hidden file contents  
- Reconstructs the original hidden file

---

## ✨ Features

- LSB-based encoding & decoding  
- Magic-string authentication  
- Stores/extracts metadata (extension, file size)  
- BMP capacity validation  
- Supports multiple file types  
- Preserves BMP header and unused bytes  
- Detailed error handling  
- Fully command-line based  

---

## 🛠️ Command Usage

### **Help**
```bash
./a.out -h
