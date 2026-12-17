# Day 04

## Part 1

- it is such a combinatorially painful problem
- the longest string is 9 characters long, so factorial algorithms will work
- can I even come up with a brute force to solve it?

### Solution

- non-polynomial time algorithm developed

```txt
total=7920
./a.out < input.txt  1.19s user 0.00s system 99% cpu 1.193 total
```

## Part 2

### Shape

- try patterns of length `[1,n-1]`
- a pattern of length `p` can be checked in linear time with a `p`-sized sliding window

### Write Up

- needed to get intuition for `O(n^2)` solution
- input size is `2*10^4` implying a quadratic will run in a second
- you can do things on all sizes or substrings

- it was really hard to decide where to start the pattern
- how do you know where to align

```txt
input=o??v???y

ans1=ovyvo

o??v???y||
ovyvoovyvo this pattern perfectly fits if aligned at the start
|-1-||-2-|

ans2=voovy

||o??v???y
voovyvoovy this pattern needs to chop of 2 from the start
|-n-||-n-|
```

- the **key** is that if the optimal pattern has length `n` then all 
  letters must be matched `n` away
  - i.e. `b[i] == b[i+n]` for all `i`

- how do deal with the wildcard `?`s?
  - they need to be matched based off a real letter that is in the original barcode
  - e.g. if you know barcode has length 5 then `o_____?` the `?` must be an `o`

- you can process solutions in order of increasing size and early terminate

### Cool Shell Script to Test Input

- run part 2 solution on part 1 input (i.e. each line is a barcode)

```sh
while read line; do echo "$line" | ./a.out ; done < sample.txt
```
