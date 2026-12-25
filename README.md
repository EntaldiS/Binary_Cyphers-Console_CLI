# Binary_Cyphers-Console_CLI
- Any system files are operable
- CLI(command line interface)
- Interactive console menu
- XOR, RC4, XTEA 128 bites ciphers realisation
- Key generation

 ## Quick start (CLI):
 - `Cypher.exe xor "key" "in.png" "out.png"` Encrypts file using XOR algorithm. Same callout for decryption with swapped file paths
 - `Cypher.exe rc4 "key" "in.png" "out.png"` Encrypts file using RC4 algorithm. Same callout for decryption with swapped file paths
 - `Cypher.exe xtea1 "key" "in.png" "out.png"` Encrypts file using XTEA 128 bites key algorithm. If key is not 16 characters long then generates new one
 - `Cypher.exe xtea2 "QLHwI{75N{vCc2OQ" "out.png" "decrypted_out.png"` Decrypts file using XTEA 128 bites key algorithm. If key is not 16 characters long then error message will be shown
 - `Cypher.exe getkey` Generates 16 characters key

# NOTE!
- XOR and RC4 are weak ciphers and were included in the project in educational purposes!
