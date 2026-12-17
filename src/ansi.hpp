#pragma once
#include <string_view>
#include <string>

namespace ansi
{
    // color normal foreground
    constexpr const std::string_view black    {"\033[30m"};
    constexpr const std::string_view red      {"\033[31m"};
    constexpr const std::string_view green    {"\033[32m"};
    constexpr const std::string_view yellow   {"\033[33m"};
    constexpr const std::string_view blue     {"\033[34m"};
    constexpr const std::string_view magenta  {"\033[35m"};
    constexpr const std::string_view cyan     {"\033[36m"};
    constexpr const std::string_view white    {"\033[37m"};

    // color bright foreground
    constexpr const std::string_view bright_black   {"\033[90m"};
    constexpr const std::string_view bright_red     {"\033[91m"};
    constexpr const std::string_view bright_green   {"\033[92m"};
    constexpr const std::string_view bright_yellow  {"\033[93m"};
    constexpr const std::string_view bright_blue    {"\033[94m"};
    constexpr const std::string_view bright_magenta {"\033[95m"};
    constexpr const std::string_view bright_cyan    {"\033[96m"};
    constexpr const std::string_view bright_white   {"\033[97m"};

    // color normal background
    constexpr const std::string_view bg_black   {"\033[40m"};
    constexpr const std::string_view bg_red     {"\033[41m"};
    constexpr const std::string_view bg_green   {"\033[42m"};
    constexpr const std::string_view bg_yellow  {"\033[43m"};
    constexpr const std::string_view bg_blue    {"\033[44m"};
    constexpr const std::string_view bg_magenta {"\033[45m"};
    constexpr const std::string_view bg_cyan    {"\033[46m"};
    constexpr const std::string_view bg_white   {"\033[47m"};

    // text style
    constexpr const std::string_view bold           {"\033[1m"};
    constexpr const std::string_view dim            {"\033[2m"};
    constexpr const std::string_view italic         {"\033[3m"};
    constexpr const std::string_view underline      {"\033[4m"};
    constexpr const std::string_view inverse        {"\033[7m"};
    constexpr const std::string_view strike_through {"\033[9m"};

    // cursor position
    inline std::string move(const int row, const int col)
    {
        return "\033[" + std::to_string(row) + ";" 
                       + std::to_string(col) + "H";
    }

    // clear 
    constexpr const std::string_view clear_screen {"\033[2J\033[H"};
    constexpr const std::string_view clear_line   {"\033[2K"};
    constexpr const std::string_view hide_cursor  {"\033[?25l"};
    constexpr const std::string_view show_cursor  {"\033[?25h"};
    constexpr const std::string_view home         {"\033[H"};

    // alternate screen
    constexpr const std::string_view alt_screen  {"\033[?1049h"};
    constexpr const std::string_view main_screen {"\033[?1049l"};
    
    // reset all
    constexpr const std::string_view reset {"\033[0m"};
}
