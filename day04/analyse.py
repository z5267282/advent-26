with open('input.txt') as f:
    board = f.readlines()
    print('#rows                            : {}'.format(len(board)))
    print('the longest string is            : {}'.format(max(len(b) for b in board)))
    print('the most wildcards in any string : {}'.format(max(b.count('?') for b in board)))
