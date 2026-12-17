# Day 06

## Part 1

### Initial Idea

- work in rings
- remove outter rings until only 1 element is left
- it is given that the adjacencies will form a square grid
- the outter ring is any node with a degree of 2 (corner) or 3 (outter edge)

### Hesitation

- this is a famous algorithm but I'm forgetting how to do it in linear time
  - need a queue, but how can you efficiently know which next elements to enqueue?
