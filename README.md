SecureVault Pro

SecureVault Pro is a simple file encryption and decryption tool built in C++. It allows users to securely encrypt and decrypt files using a password-based XOR method. All activities, such as encryption, decryption, and failed login attempts, are logged with timestamps.

Author

Raja Ali Shahid – Cybersecurity Enthusiast & Developer
Email: rajaalishahid2005@gmail.com

Features

Password-protected access to the program.

Encrypt files using a custom password.

Decrypt files using the same password.

Activity logging with timestamps (activity.log).

Cross-platform support for Windows and Linux.

Installation

Clone the repository:

git clone https://github.com/your-username/SecureVault-Pro.git

Navigate to the project folder:

cd SecureVault-Pro

Compile the program:

Windows (using g++):

g++ -o SecureVault main.cpp

Linux / macOS:

g++ -o SecureVault main.cpp
Usage

Run the program:

./SecureVault      # Linux/macOS
SecureVault.exe    # Windows

Enter the Master Password:

Default: secure123

Select an option:

1 – Encrypt a file

2 – Decrypt a file

Enter the filename and encryption/decryption password.

The processed file will be saved as:

encrypted_<filename> for encrypted files

decrypted_<filename> for decrypted files

Example
Enter Master Password: secure123
1. Encrypt File
2. Decrypt File
Enter choice: 1
Enter file name: sample.txt
Enter encryption password: mypass
File Encrypted Successfully.
Notes

XOR encryption is not secure for production use. This tool is intended for educational purposes.

Ensure you remember your encryption password; otherwise, decryption is impossible.

All activities are logged in activity.log with timestamps.

Contributing

Feel free to open issues or submit pull requests. Make sure to test your changes and maintain cross-platform compatibility.

License

This project is licensed under the MIT License – see LICENSE
 for details.
