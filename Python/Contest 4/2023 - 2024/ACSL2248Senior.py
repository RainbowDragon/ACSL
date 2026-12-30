#
# ACSL 2023-2024 - Contest 4 - ACSL 2248 - Senior Division
#

ROW_COUNT = 8
COL_COUNT = 5
DR = (0, -1, 0, 1, -1, -1, 1, 1)
DC = (-1, 0, 1, 0, -1, 1, 1, -1)


def get_last_value(total):
    last_value = 2
    while last_value < total:
        last_value *= 2
    return last_value


def get_max_value(board):
    return max(board[r][c] for r in range(ROW_COUNT) for c in range(COL_COUNT))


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


def find_all_path(board, best_paths, row, col, path, is_first, last_value):
    found = False
    for k in range(len(DR)):
        next_row = row + DR[k]
        next_col = col + DC[k]
        if not (0 <= next_row < ROW_COUNT and 0 <= next_col < COL_COUNT):
            continue

        neighbor_val = board[next_row][next_col]
        if is_first:
            if neighbor_val == board[row][col]:
                value = board[row][col]
                board[row][col] = board[next_row][next_col] = 0
                next_path = f"{row}{col} {next_row}{next_col}"
                find_all_path(board, best_paths, next_row, next_col, next_path, False, value)
                board[row][col] = board[next_row][next_col] = value
        elif neighbor_val == last_value or neighbor_val == last_value * 2:
            found = True
            board[next_row][next_col] = 0
            next_path = f"{path} {next_row}{next_col}"
            find_all_path(board, best_paths, next_row, next_col, next_path, False, neighbor_val)
            board[next_row][next_col] = neighbor_val

    if not is_first and not found:
        path_len = len(path)
        if path_len > best_paths["max_len"]:
            best_paths["max_len"] = path_len
            best_paths["paths"] = {path}
        elif path_len == best_paths["max_len"]:
            best_paths["paths"].add(path)


def play_one_round(board):
    best_paths = {"max_len": 0, "paths": set()}

    for r in range(ROW_COUNT):
        for c in range(COL_COUNT):
            find_all_path(board, best_paths, r, c, "", True, -1)

    chosen_path = min(best_paths["paths"])
    path_tokens = chosen_path.split()

    total = 0
    row = 0
    col = 0
    for token in path_tokens:
        location = int(token)
        row = location // 10
        col = location % 10
        total += board[row][col]
        board[row][col] = 0

    board[row][col] = get_last_value(total)

    max_value = get_max_value(board)
    min_value = max_value // 128
    replenish_board(board, min_value)
    shift_board(board)
    fill_board(board, max_value, min_value)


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

    for _ in range(3):
        play_one_round(board)

    return " ".join(str(board[r][c]) for r in range(ROW_COUNT) for c in range(COL_COUNT))


if __name__ == "__main__":
    inputs = [
        "4 128 4 128 32 16 16 4 256 16 32 4 16 64 4 8 64 64 256 8 16 2 2 256 4 32 128 2 64 8 256 32 128 16 2 8 32 32 4 32",
        "256 128 64 128 32 32 16 8 256 16 4 2 16 64 4 4 128 64 256 8 16 16 2 256 4 32 64 2 64 8 256 2 128 16 2 8 128 256 4 32",
        "256 16 256 2 32 2 16 2 16 8 32 2 256 64 16 4 2 128 2 32 8 8 32 256 2 2 4 8 32 128 16 16 32 64 256 4 16 128 4 8",
        "256 8 4 16 128 64 4 32 256 256 8 32 8 4 2 64 128 8 2 8 64 16 64 16 128 4 4 4 4 64 64 2 8 8 32 128 128 128 64 4",
        "4 16 8 2 32 2 2 8 32 4 2 16 16 4 128 128 8 4 2 128 128 64 8 128 128 4 2 16 32 16 8 8 128 16 32 32 8 128 2 128",
        "2 2 32 16 2 2 8 256 2 128 32 16 64 16 32 8 8 4 16 4 8 8 32 64 2 64 8 64 8 256 128 256 16 8 32 16 2 2 128 2",
        "2 4 256 128 4 256 32 8 64 64 64 128 16 256 64 64 4 4 64 64 64 4 8 64 2 32 4 2 128 256 16 64 64 2 8 256 32 32 32 2",
        "32 4 128 128 4 2 128 16 2 128 8 256 256 16 256 256 128 8 256 2 64 64 256 64 128 64 16 8 8 64 256 256 16 2 8 2 64 256 32 256",
        "2 2 32 32 8 2 32 128 256 32 64 128 64 32 32 64 128 16 8 64 8 4 256 64 64 64 256 64 64 4 8 128 64 32 256 256 256 128 64 8",
        "256 128 64 32 16 64 4 64 64 64 16 64 32 4 64 256 128 8 16 16 16 64 32 8 64 8 2 2 128 128 128 4 64 256 8 64 256 8 128 256",
    ]

    expected_outputs = [
        "4096 2048 1024 512 256 4096 128 64 32 4096 32 2048 1024 512 256 512 128 64 32 4096 32 2048 1024 256 512 256 256 256 256 64 32 128 64 256 1024 1024 128 256 64 32",
        "4096 4096 2048 1024 256 4096 512 256 128 4096 32 64 32 4096 256 512 2048 1024 2048 4096 32 128 64 512 512 4096 2048 1024 32 64 32 128 64 512 1024 1024 2048 1024 32 32",
        "8192 4096 2048 1024 512 256 128 64 8192 4096 2048 1024 512 256 128 1024 2048 1024 512 64 256 128 64 128 256 2048 8192 256 1024 64 64 512 64 1024 512 256 128 128 1024 256",
        "2048 1024 512 256 128 64 32 16 2048 1024 512 512 256 128 64 32 256 32 16 2048 256 16 1024 512 256 64 2048 128 64 128 64 512 128 16 64 128 128 128 64 32",
        "1024 512 256 128 64 64 32 16 128 512 1024 8 1024 1024 32 32 512 256 64 1024 256 16 8 8 32 128 256 128 64 32 128 128 128 1024 256 32 64 16 32 128",
        "1024 1024 512 256 64 32 512 128 64 1024 512 16 256 32 128 1024 256 8 16 32 128 16 256 128 512 64 8 32 8 32 128 8 64 8 256 16 256 16 128 32",
        "4096 2048 1024 512 256 256 128 64 32 2048 4096 2048 1024 512 256 4096 2048 1024 512 64 128 64 32 4096 1024 1024 512 1024 512 128 256 32 128 64 4096 256 2048 32 128 1024",
        "32768 16384 8192 4096 2048 1024 512 256 32768 16384 8192 4096 2048 1024 512 256 32768 16384 8192 512 32768 4096 2048 1024 8192 512 256 4096 2048 1024 2048 256 256 2048 1024 256 256 256 8192 256",
        "16384 8192 4096 2048 1024 512 256 128 16384 8192 4096 2048 1024 512 256 128 16384 8192 4096 1024 2048 1024 512 256 256 1024 256 128 2048 2048 16384 2048 1024 512 1024 512 2048 2048 256 256",
        "8192 4096 2048 1024 512 256 128 64 8192 4096 2048 1024 512 256 128 128 64 8192 256 2048 2048 4096 2048 128 256 64 1024 1024 128 64 8192 512 512 256 64 256 256 512 128 2048",
    ]

    for i, (board_values, expected) in enumerate(zip(inputs, expected_outputs), start=1):
        actual = play_2248(board_values)
        if expected == actual:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")