import time
import hmac
import hashlib
import requests

def generate_totp(email):
    # Step 1: Generate shared secret
    secret = (email + "HENNGECHALLENGE004").encode("ascii")

    # Step 2: Calculate time counter
    counter = int(time.time()) // 30

    # Step 3: Convert counter to 8 bytes
    counter_bytes = counter.to_bytes(8, byteorder="big")

    # Step 4: Generate HMAC-SHA-512
    hash_result = hmac.new(
        secret,
        counter_bytes,
        hashlib.sha512
    ).digest()

    # Step 5: Dynamic truncation
    offset = hash_result[-1] & 0x0F

    binary = int.from_bytes(
        hash_result[offset:offset + 4],
        byteorder="big"
    ) & 0x7FFFFFFF

    # Step 6: Generate 10-digit password
    otp = binary % (10 ** 10)

    return str(otp).zfill(10)


def main():
    email = "chungwyong@gmail.com"
    gist_url = "https://gist.github.com/CHUNG-WEI-YONG/2c65378aba50e64f07e3a3eab0cb6110"

    url = "https://api.challenge.hennge.com/challenges/backend-recursion/004"

    data = {
        "github_url": gist_url,
        "contact_email": email,
        "solution_language": "python"
    }

    password = generate_totp(email)

    response = requests.post(
        url,
        json=data,
        auth=(email, password),
        timeout=30
    )

    print("Status:", response.status_code)
    print("Message:", response.text)


if __name__ == "__main__":
    main()