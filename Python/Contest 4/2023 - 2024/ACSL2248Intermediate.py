#
# ACSL 2023-2024 - Contest 4 - ACSL 2248 - Intermediate Division
#

ROW_COUNT = 8
COL_COUNT = 5
DR = (0, 0, 1, 1, 1)
DC = (-1, 1, -1, 0, 1)


def get_last_value(total):
    last_value = 2
    while last_value < total:
        last_value *= 2
    return last_value


def replenish_board(board, min_value):
    for r in range(ROW_COUNT):
        for c in range(COL_COUNT):
            if board[r][c] < min_value:
                board[r][c] = 0


def shift_board(board):
    for c in range(COL_COUNT):
        temp = [0] * ROW_COUNT
        index = ROW_COUNT - 1
        for r in range(ROW_COUNT - 1, -1, -1):
            if board[r][c] > 0:
                temp[index] = board[r][c]
                index -= 1
        for r in range(ROW_COUNT):
            board[r][c] = temp[r]


def fill_board(board, max_value, min_value):
    value = max_value
    for r in range(ROW_COUNT):
        for c in range(COL_COUNT):
            if board[r][c] == 0:
                board[r][c] = value
                value = value // 2 if value > min_value else max_value


def find_starting_pair(board):
    for r in range(ROW_COUNT):
        for c in range(COL_COUNT):
            for k in range(1, len(DR)):
                nr = r + DR[k]
                nc = c + DC[k]
                if 0 <= nr < ROW_COUNT and 0 <= nc < COL_COUNT and board[r][c] == board[nr][nc]:
                    return r, c, nr, nc, board[r][c]
    return None


#
# Complete the 'play_2248' function below.
#
# The function is expected to return a STRING.
# The function accepts STRING board_values as parameter.
#
def play_2248(board_values):
    board_value_list = board_values.split()
    board = [
        [int(board_value_list[r * COL_COUNT + c]) for c in range(COL_COUNT)]
        for r in range(ROW_COUNT)
    ]
    max_value = max(val for row in board for val in row)

    total = 0
    row = 0
    col = 0
    last_value = 0

    pair = find_starting_pair(board)
    if pair is not None:
        r1, c1, r2, c2, last_value = pair
        total += last_value * 2
        board[r1][c1] = 0
        board[r2][c2] = 0
        row, col = r2, c2

    while True:
        extended = False
        for k in range(len(DR)):
            nr = row + DR[k]
            nc = col + DC[k]
            if 0 <= nr < ROW_COUNT and 0 <= nc < COL_COUNT:
                val = board[nr][nc]
                if val == last_value or val == last_value * 2:
                    last_value = val
                    total += val
                    row, col = nr, nc
                    board[nr][nc] = 0
                    extended = True
                    break
        if not extended:
            break

    board[row][col] = get_last_value(total)

    max_value = max(max_value, board[row][col])
    min_value = max_value // 128
    replenish_board(board, min_value)
    shift_board(board)
    fill_board(board, max_value, min_value)

    return " ".join(str(board[r][c]) for r in range(ROW_COUNT) for c in range(COL_COUNT))


if __name__ == "__main__":
    inputs = [
        "8 128 4 128 32 16 16 4 256 16 32 4 16 64 4 8 64 64 256 8 16 2 2 256 4 32 128 2 64 8 256 32 128 16 2 8 64 64 128 32",
        "256 128 64 128 32 32 16 8 256 16 4 2 16 64 4 4 128 32 256 8 16 16 64 256 4 32 64 2 64 8 256 2 128 16 2 8 128 256 4 32",
        "256 16 256 2 32 2 32 2 16 8 32 2 256 64 16 4 2 128 2 32 8 8 32 256 2 2 4 8 32 128 2 16 32 64 256 4 2 128 4 8",
        "8 8 16 64 64 256 2 128 16 4 4 64 4 64 16 256 16 64 64 32 32 64 64 256 128 8 128 64 2 16 4 16 256 4 8 64 256 32 16 64",
        "4 16 8 2 32 2 2 8 32 4 2 16 16 4 128 128 32 4 2 128 128 64 8 128 128 4 2 16 32 16 8 8 128 64 32 32 8 128 2 128",
        "2 2 32 16 2 2 8 256 2 128 4 16 64 16 32 8 8 4 16 4 8 8 32 64 2 64 8 64 8 256 128 256 16 8 32 16 32 64 128 2",
        "2 4 256 128 4 256 32 8 64 64 64 128 16 256 64 64 4 4 64 64 64 4 8 64 2 32 4 2 128 256 16 64 64 2 8 256 32 32 32 2",
        "256 8 4 16 128 64 4 32 256 256 8 32 8 4 2 64 8 8 2 8 64 16 64 16 128 4 4 4 32 64 64 2 8 8 32 128 128 128 64 4",
        "256 16 256 2 32 2 32 2 16 8 32 2 256 64 16 4 2 128 2 32 8 8 32 256 2 2 4 8 32 128 16 16 32 64 256 4 16 128 4 8",
        "2 64 32 32 8 32 32 128 256 32 64 128 64 32 32 64 128 16 8 64 8 4 256 64 64 64 256 64 64 4 8 128 64 32 256 256 256 128 64 8",
    ]

    expected_outputs = [
        "512 256 128 128 64 32 16 8 256 32 4 512 256 64 16 8 128 64 256 4 16 128 32 256 8 32 16 16 64 4 256 64 64 16 8 8 128 128 512 32",
        "1024 512 256 128 64 32 16 8 128 1024 256 512 256 256 128 32 64 32 64 32 16 16 8 256 16 32 128 64 256 8 256 128 8 64 8 8 16 1024 16 32",
        "512 256 128 64 32 16 8 4 512 32 256 128 64 32 8 16 8 256 16 16 4 512 256 64 32 256 16 128 256 128 32 32 32 32 256 4 4 512 4 8",
        "1024 512 256 128 64 32 16 8 1024 512 256 128 64 32 16 256 8 1024 512 64 256 64 256 64 128 32 16 128 64 16 8 16 64 256 8 64 1024 32 16 64",
        "512 256 128 64 32 32 16 8 4 4 4 512 256 128 128 128 64 4 32 128 512 32 8 4 128 4 16 16 128 16 8 8 128 32 32 32 8 128 64 128",
        "512 256 128 64 32 16 8 4 16 512 256 128 32 16 64 32 16 256 16 128 8 4 64 64 32 64 8 4 8 4 128 16 32 8 256 16 256 64 512 32",
        "1024 512 256 128 64 256 32 16 8 1024 64 512 256 256 128 64 64 8 32 16 64 32 16 8 1024 32 128 8 128 512 16 64 64 256 1024 256 32 32 32 8",
        "256 128 64 16 128 256 32 16 256 256 64 8 32 4 2 64 32 8 2 8 64 64 64 16 128 4 4 4 32 64 64 2 8 8 32 128 128 128 64 4",
        "256 128 64 32 32 16 8 4 16 8 2 256 256 64 16 256 16 256 2 32 2 32 128 256 2 32 2 32 32 128 2 4 32 64 256 4 128 128 4 8",
        "1024 512 256 128 64 32 32 16 8 1024 64 512 256 256 8 64 64 128 8 32 8 32 16 64 64 64 1024 64 64 64 8 128 64 32 256 256 256 128 64 8",
    ]

    for i, (board_values, expected) in enumerate(zip(inputs, expected_outputs), start=1):
        actual = play_2248(board_values)
        if expected == actual:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")