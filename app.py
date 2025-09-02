import random

characters = 'abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789'

# Generate a 4-character password
def password_maker():
    password = ''
    for _ in range(4):
        password += random.choice(characters)
    return password

password = password_maker()
print(f"Generated password: {password}")

import itertools

characters = 'abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789'
def fast_crack(target):
    for attempts, candidate in enumerate(itertools.product(characters, repeat=len(target)), 1):
        candidate = ''.join(candidate)
        if candidate == target:
            print(f"Password found: {candidate} in {attempts} attempts")
            return

fast_crack(password)
