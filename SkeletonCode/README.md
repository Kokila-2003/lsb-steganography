# Image Steganography Using LSB (C Language)

## 1. Project Overview
This project implements **Image Steganography** using the **Least Significant Bit (LSB)** technique in the C programming language.  
The program hides a secret file inside a **24-bit BMP image** without visibly changing the image.  
The hidden file can later be extracted using the decoding process.

---

## 2. Objectives
- Hide a secret file inside a BMP image.
- Retrieve the hidden file from the encoded image.
- Maintain image quality after encoding.
- Support different file types (txt, pdf, c, png, etc.).

---

## 3. Features
- Encode any file type inside a BMP image.
- Decode and retrieve the original secret file.
- Uses LSB (Least Significant Bit) technique.
- Automatic handling of secret file extension.
- No visible distortion in the encoded image.
- Command-line based interface.

---

## 4. How LSB Steganography Works

Each byte of secret data contains **8 bits**.  
In LSB steganography, each bit is stored in the **least significant bit** of an image byte.

### Rule

### Storage Table

| Data Type        | Size      | Bits      | Image Bytes Needed |
|------------------|-----------|-----------|--------------------|
| char             | 1 byte    | 8 bits    | 8 bytes            |
| int              | 4 bytes   | 32 bits   | 32 bytes           |
| file (100 bytes) | 100 bytes | 800 bits  | 800 bytes          |

---

## 5. Encoding Process

1. Read and validate command-line arguments.
2. Open source BMP image and secret file.
3. Check if the image has enough capacity.
4. Copy the BMP header to the output image.
5. Encode the following data:
   - Magic string
   - Secret file extension size
   - Secret file extension
   - Secret file size
   - Secret file data
6. Copy remaining image data.
7. Generate the **stego image**.

---

## 6. Decoding Process

1. Open the stego image.
2. Skip the BMP header.
3. Decode and verify the magic string.
4. Extract:
   - Secret file extension size
   - Secret file extension
   - Secret file size
   - Secret file data
5. Recreate the original secret file.

---

## 7. Project Structure

main.c
encode.c
decode.c
encode.h
decode.h
common.h
types.h
README.md

---

## 8. Compilation

Compile all source files using GCC:

```bash
gcc *.c
```

This generates the executable:
a.out

Encoding
./a.out -e <source.bmp> <secret_file> [output.bmp]

Decoding
./a.out -d <stego.bmp> [output_name]

---

## 9.Limitations

1. Works only with 24-bit BMP images.

2. Not suitable for compressed formats like:

   1. JPEG
   2. PNG 
   3. GIF