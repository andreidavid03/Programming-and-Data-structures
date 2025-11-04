#!/usr/bin/env python3

def main():
    capital_count = 0
    
    while True:
        char = input("Enter a character: ")
        
        if char == '?':
            break
            
        if char.isupper() and char.isalpha():
            capital_count += 1
    
    print(capital_count)

if __name__ == "__main__":
    main()