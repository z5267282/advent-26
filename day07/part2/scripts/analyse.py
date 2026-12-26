'''Analyse the dependencies of the key given as the first command line
argument'''

import re
import sys

def main():
    with open('input.txt', 'r') as f:
        analysis = find_line(sys.argv[1], [l.strip() for l in f.readlines()])
        print('\n'.join(a for a in analysis))

def find_line(key: str, lines: list[str]) -> list[str]:
    ans = []
    for line in lines:
        if info := re.fullmatch(r'([^ ]+) is at .*', line):
            if key == info.group(1):
                ans.append(line)
        if info := re.fullmatch(r'([^ ]+) is .* from ([^ ]+)', line):
            if key == info.group(1) or key == info.group(2):
                ans.append(line)
        if info := re.fullmatch(r'([^ ]+) is between ([^ ]+) and ([^ ]+)', line):
            if key in [info.group(1), info.group(2), info.group(3)]:
                ans.append(line)

    return ans

if __name__ == '__main__':
    main()
