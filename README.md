# 🔐 Binary XOR Cipher (Fun Encryption Project)

This is a **console-based encryption and decryption project written in C++**.
It uses a **custom 5-bit binary mapping** for lowercase English characters and applies **XOR with a user-provided key** to encrypt and decrypt messages.

⚠️ This project is created **for learning, experimentation, and fun chatting**, not for real-world secure communication.

---

## ✨ Features

- Encrypts lowercase English text into binary form
- Decrypts binary back to readable English
- Uses a **custom 5-bit character mapping**
- Key-based XOR encryption
- Menu-driven program (runs until exit)
- Handles space and basic punctuation (`. , ? "`)
- Simple and beginner-friendly logic

---

## 🧠 How It Works (Brief)

1. Each lowercase character is mapped to a **5-bit binary value**
2. The key is converted into 5-bit blocks using ASCII masking
3. Encryption:
   - `Cipher = PlainText ⊕ Key`
4. Decryption:
   - `PlainText = Cipher ⊕ Key`
5. The key repeats if the message is longer than the key

Because XOR is reversible, **the same key is used for both encryption and decryption**.

---

## 🔑 About the Key

- The key can contain **any characters** (`#@$%^&`, letters, etc.)
- Each key character is reduced to 5 bits internally
- A **long, random key** gives better protection
- Reusing short keys is discouraged

---

## 🛡️ Security Disclaimer

✔ It is suitable for:

- Learning how XOR-based encryption works
- Understanding key-based ciphers
- Fun encrypted chatting between friends
- Practicing C++ and data structures

Professional encryption systems like **AES, RSA, etc.** are far more secure and complex.

---

## 🎯 Why This Project Exists

This project was built to:

- Explore how encryption works internally
- Learn about XOR and binary representations
- Build something creative from scratch
- Share a fun idea with friends on GitHub

---

## 🚀 How to Run

1. Compile using any C++ compiler:

   ```bash
   g++ cipher.cpp -o cipher
   ```
2. Run the program:

   ```bash
   ./cipher
   ```
3. Choose:

   - 1 for Encryption
   - 2 for Decryption
   - 3 to Exit
