#!/usr/bin/env python3

import math

def main():
    a = int(input("Enter an integer: "))
    b = float(input("Enter a float: "))
    
    sqrt_a = math.sqrt(a)
    b_power_a = b ** a
    
    print(f"{sqrt_a:.6f}")
    print(f"{b_power_a:.2f}")

if __name__ == "__main__":
    main()