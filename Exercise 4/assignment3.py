#!/usr/bin/env python3

def main():
    strings = []
    
    for i in range(5):
        string = input(f"Enter string {i+1}: ")
        strings.append(string)
    
    strings.sort()
    
    for string in strings:
        print(string)

if __name__ == "__main__":
    main()