def main():
    with open('input.txt', 'r') as f:
        analysis = find_line('X', f.readlines())
        print(analysis)

def find_line(key: str, lines: list[str]) -> list[str]:
    return [ line for line in lines \
            if line.startswith(f'^{key} is at') \
                or line.endswith(f'from {key}') \
                or line.startswith(f'{key} is between') \
                or f'is between {key}' in line \
                or f' and {key}' in line
    ]

if __name__ == '__main__':
    main()
