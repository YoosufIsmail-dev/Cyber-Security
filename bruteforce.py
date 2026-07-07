'''
Forage AIG Cybersecurity Program
Bruteforce starter template
'''

from zipfile import ZipFile

# Use a method to attempt to extract the zip file with a given password
def attempt_extract(zf_handle, password):
    try:
        zf_handle.extractall(pwd=password)
        return True
    except Exception:
        return False


def main():
    print("[+] Beginning bruteforce ")
    with ZipFile('enc.zip') as zf:
        with open('rockyou.txt', 'rb') as f:
            # Iterate through password entries in rockyou.txt
            for line in f:
                password = line.strip()

                # Attempt to extract the zip file using each password
                if attempt_extract(zf, password):
                    # Handle correct password extract
                    print(f"[+] Password found: {password.decode('utf-8', errors='ignore')}")
                    return

            # Handle incorrect password attempt (loop finished, nothing matched)
            print("[+] Password not found in list")


if __name__ == "__main__":
    main()
