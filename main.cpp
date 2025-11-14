import std;

struct Board
{
    static constexpr auto SIZE = 3;
    static constexpr auto EMPTY = ' ';

    std::array<std::array<char, SIZE>, SIZE> m_cells;

    Board()
    {
        clear();
    }

    void clear()
    {
        for (auto& row : m_cells)
        {
            std::ranges::fill(row, EMPTY);
        }
    }

    bool tryMove(char c, int row, int column)
    {
        if (row < 0 || row >= SIZE || column < 0 || column >= SIZE || m_cells[row][column] != EMPTY)
        {
            return false;
        }
        m_cells[row][column] = c;
        return true;
    }

    void print() const
    {
        for (const auto& row : m_cells)
        {
            std::cout << row.front();
            for (auto c : row | std::views::drop(1))
            {
                std::cout << '|' << c;
            }
            std::cout << '\n';
        }
    }

    bool victory(char c) const
    {
        for (const auto& row : m_cells)
        {
            if (std::ranges::all_of(row, [c](auto cell){ return cell == c; }))
            {
                return true;
            }
        }
        for (auto col = 0; col < SIZE; ++col)
        {
            if (std::ranges::all_of(m_cells, [c, col](const auto& row){ return row[col] == c; }))
            {
                return true;
            }
        }
        return std::ranges::all_of(std::views::iota(0, SIZE), [this, c](auto i) { return m_cells[i][i] == c; })
               || std::ranges::all_of(std::views::iota(0, SIZE), [this, c](auto i) {
                   return m_cells[i][SIZE - i - 1] == c;
               });
    }
};

enum class Player
{
    X,
    O
};

Player operator!(Player player)
{
    return static_cast<Player>(!static_cast<bool>(player));
}

char getChar(Player player)
{
    return player == Player::X ? 'X' : 'O';
}

int main()
{
    Board board;
    for (auto currentPlayer = Player::X;; currentPlayer = !currentPlayer)
    {
        board.print();

        std::print("Choose {}'s next move (row, column; -1 -1 to quit): ", getChar(currentPlayer));
        int row;
        int column;
        while (true)
        {
            std::cin >> row >> column;
            if (!std::cin)
            {
                if (std::cin.eof())
                {
                    return 0;
                }
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::print("Invalid input, please try again: ");
                continue;
            }
            if (row == -1 && column == -1)
            {
                return 0;
            }
            if (!board.tryMove(getChar(currentPlayer), row, column))
            {
                std::print("Invalid move, please try again: ");
                continue;
            }
            if (board.victory(getChar(currentPlayer)))
            {
                board.print();
                std::println("{} wins!", getChar(currentPlayer));
                board.clear();
                currentPlayer = Player::O;
            }
            break;
        }
    }
}