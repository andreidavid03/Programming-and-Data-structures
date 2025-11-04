#!/usr/bin/env python3

import math

class Circle:
    def __init__(self, radius):
        self.__radius = radius
    
    def getRadius(self):
        return self.__radius
    
    def setRadius(self, radius):
        self.__radius = radius
    
    def getArea(self):
        return math.pi * self.__radius ** 2
    
    def getCircumference(self):
        return 2 * math.pi * self.__radius

def main():
    radius = float(input("Enter the radius: "))
    
    circle = Circle(radius)
    
    area = circle.getArea()
    circumference = circle.getCircumference()
    
    print(f"Area: {area:.4f}")
    print(f"Circ: {circumference:.4f}")

if __name__ == "__main__":
    main()