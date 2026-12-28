import re
import sys


def main():
    acc = 2026

    for line in sys.stdin:
        line = line.strip()
        if ' if ' in line:
            lhs, rhs = line.split(' if ', maxsplit=1)
            # rhs must look like 'acc < 460'
            bound = int(re.split(' [<>] ', rhs, maxsplit=1)[1])
            if ('<' in rhs and acc < bound) or ('>' in rhs and acc > bound):
                    acc = process_plain(lhs, acc)
        else:
            acc = process_plain(line, acc)

    print(acc)


def process_plain(line: str, acc: int) -> int:
    '''Process an instruction line without a trailing conditional'''

    if line.startswith('acc = acc + '):
        offset = line.split('acc = acc + ', maxsplit=1)[1]
        acc += int(offset)
    elif match := re.match(r'acc = ([^ ]+) - acc', line):
        start = int(match.group(1))
        acc = start - acc

    return acc

if __name__ == '__main__':
    main()
