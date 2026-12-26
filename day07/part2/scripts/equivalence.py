'''Find all points that are equivalent at initial instruction depth'''


from collections import defaultdict


def main():
    with open('../input.txt') as f:
        ins = [l.strip() for l in f.readlines()]

    betweens, froms = equivalences(ins)

    # we only care about repeated equivalences
    print('betweens')
    for key, items in betweens.items():
        if len(items) > 1:
            print(f'  - {key}:{items}')

    print('')
    print('froms')
    for key, items in froms.items():
        if len(items) > 1:
            print(f'  - {key}:{items}')


def equivalences(ins: list[str]) -> tuple[defaultdict(set), defaultdict(set)]:
    '''Return betweens and froms'''
    betweens, froms = defaultdict(set), defaultdict(set)
    for i in ins:
        # * is between * and *
        if ' is between ' in i:
            src, key = i.split(' ', maxsplit=1)
            betweens[key].add(src)
        # * is *,* from *
        elif ' from ' in i:
            src, key = i.split(' ', maxsplit=1)
            froms[key].add(src)

    return betweens, froms


if __name__ == '__main__':
    main()
