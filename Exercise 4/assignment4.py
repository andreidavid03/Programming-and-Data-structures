#!/usr/bin/env python3

import random

def main():
    frequency = [0] * 11
    
    for _ in range(100):
        dice1 = random.randint(1, 6)
        dice2 = random.randint(1, 6)
        sum_dice = dice1 + dice2
        
        frequency[sum_dice - 2] += 1
    
    for i in range(11):
        sum_value = i + 2
        count = frequency[i]
        print(f"{count} times the sum was {sum_value}")

if __name__ == "__main__":
    main()