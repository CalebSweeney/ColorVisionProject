# ColorConverter

## Description

**version 3.0**

A project that takes RGB inputs, converts them to appear what a color blind person would percieve, then finds the most similair color to that approximation in a palet.


## Developer

Caleb Sweeney

## Example

To run the program, give the following commands:

```
g++ --std=c++11 *.cpp -o cvp
./cvp
```

Here is an example of the program running:

```
Select a type of color-blindness:
0: Normal Vision
1: Protanopia
2: Deuteranopia
3: Tritanopia
4: Achromatopsia
5: Exit
4
Please provide an RGB color, with spaces between each number.
50 100 25
Closest matching palette color: 73, 73, 73
Difference: 15
Would you like to add this color to the history? (1 = Yes, 0 = No)
1
Color added to history.

Select a type of color-blindness:
0: Normal Vision
1: Protanopia
2: Deuteranopia
3: Tritanopia
4: Achromatopsia
5: Exit
2
Please provide an RGB color, with spaces between each number.
50 100 25
Closest matching palette color: 109, 73, 36
Difference: 10
Would you like to add this color to the history? (1 = Yes, 0 = No)
1
Color added to history.

Select a type of color-blindness:
0: Normal Vision
1: Protanopia
2: Deuteranopia
3: Tritanopia
4: Achromatopsia
5: Exit
5

```
