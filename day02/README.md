# Part 2 Problems

I am having trouble sorting the program string. Right now the null terminator
is being considered a letter in the string.

- The string is meant to be 1,075 characters long
  - It is being read like this and the last letter is `r`
  - So the input is being read fine

I have literally no idea why the null terminator is being considered in the
string sort comparator.

## Solution

The comparator canot return true for items that are equal. Doing so runs into
undefined behaviour. To get reversed-sorting order you can simply check the
that the sort keys are greater than each other (`part2.cpp:26`).

```cpp
        return l > r;
```
