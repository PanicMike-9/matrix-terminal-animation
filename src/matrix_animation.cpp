#include <iostream>
#include <print>

#include <vector>
#include <string>

#include <chrono>
#include <thread>
#include <ctime>

#include <random>

#include "ansi.hpp"

constexpr int DELAY {100}; 
constexpr int ROWS  {48};
constexpr int COLS  {180};

// random algorithm
static std::mt19937 gen(std::random_device{}());

std::vector<char> symbol {'A', 'B', 'C', 'D', 'E', 'F'};

//updates canvas and prints 0 or 1 
void update_canvas(std::vector<std::string>& canvas, std::vector<int>& stream_len)
{
    // stream random length sizes
    constexpr int max_len {25}; 
    constexpr int min_len {10};

    // range
    std::uniform_int_distribution<> distrib(1, 50);

    // row and column
    const int& last_row = canvas.size() - 1;

    // row loop
    for (auto rows {last_row}; rows > 0; --rows)
    {
        canvas[rows] = canvas[rows - 1];
    }

    // column loop
    for (std::size_t cols {}; cols < canvas[0].size(); ++cols)
    {
        if (stream_len[cols] > 0) 
        {
            canvas[0][cols] = (distrib(gen) % 6 == 0) ? symbol[0] : symbol[1];
            canvas[2][cols] = (distrib(gen) % 4 == 0) ? symbol[2] : symbol[3];
            canvas[4][cols] = (distrib(gen) % 2 == 0) ? symbol[4] : symbol[5];

            stream_len[cols]--;
        }
        else 
        {
            canvas[0][cols] = ' ';

            if (stream_len[cols] == 0)
            {
                if (distrib(gen) % 40 == 0)
                {
                    stream_len[cols] = (distrib(gen) % (max_len - min_len + 1)) + min_len;
                }
            }
        }
    }
}

// animate the canvas
void animate(std::vector<std::string>& canvas)
{
    // stream length std::vector to create streams
    std::vector<int> stream_len(COLS);
    std::uniform_int_distribution<> color_distrib(0, 4);

    // animation loop
    while (true)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(DELAY)); // add delay

        std::print("{}", ansi::home);

        update_canvas(canvas, stream_len);

        constexpr std::array<std::string_view, 5> colors
        {
            ansi::bright_blue,
            ansi::bright_green,
            ansi::bright_red,
            ansi::bright_magenta,
            ansi::bright_yellow,
        };

        for (const std::string& row : canvas)
        {
            for (const char ch : row)
            {
                if (ch == ' ')
                {
                    std::print("{}", ch);
                }
                else
                {
                    std::print("{}{}", colors[color_distrib(gen)], ch);
                }
            }
            std::println();
        }
    }
}

void greet()
{
    std::println("{}Welcome {}To {}Matrix {}Terminal {}Animation", ansi::yellow, ansi::blue, ansi::magenta, ansi::blue, ansi::red);

    std::println("{}", ansi::bg_black);
    for (std::size_t i {}; i < symbol.size(); ++i)
    {
        std::print("{}Enter {}symbol [{}]: ", ansi::bright_magenta, ansi::bright_cyan, i + 1);
        std::cin >> symbol[i];
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

int main()
{
    srand(time(nullptr));

    std::vector<std::string> canvas(ROWS, std::string(COLS, ' '));
    canvas[0][2] = ' ';

    greet();

    // open alternate screen
    std::print("{}", ansi::alt_screen);
 
    // play animation
    animate(canvas);    

    // back to main screen
    std::print("{}", ansi::main_screen);
    std::print("{}", ansi::reset);

    return 0;
}
