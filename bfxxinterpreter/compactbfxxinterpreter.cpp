#include <cstdio>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>

int main(int argc, char** argv)
{
    if (argc < 2) throw std::runtime_error("usage: program PROGRAM.bf\n");
    std::ifstream f(argv[1], std::ios::binary);
    if (!f)
        throw std::runtime_error("Unable to open file: " +
                                 std::string(argv[1]));
    std::string code((std::istreambuf_iterator<char>(f)),
                     std::istreambuf_iterator<char>());

    std::vector<size_t> jump(code.size(), 0), stack;
    for (size_t i = 0; i < code.size(); ++i)
    {
        if (code[i] == '[')
            stack.push_back(i);
        else if (code[i] == ']' && !stack.empty())
        {
            jump[i] = stack.back();
            jump[stack.back()] = i;
            stack.pop_back();
        }
        else if (code[i] == ']')
            throw std::runtime_error("Unmatched ']'\n");
    }
    if (!stack.empty()) throw std::runtime_error("Unmatched '['\n");

    unsigned char tape[30000]{};
    size_t p = 0;
    for (size_t ip = 0; ip < code.size(); ++ip)
    {
        switch (code[ip])
        {
            case '+':
                ++tape[p];
                break;
            case '-':
                --tape[p];
                break;
            case '>':
                if (++p >= 30000)
                    throw std::runtime_error("Tape pointer out of bounds\n");
                break;
            case '<':
                if (!p)
                    throw std::runtime_error("Tape pointer out of bounds\n");
                --p;
                break;
            case '.':
                putchar(tape[p]);
                break;
            case ',':
            {
                int c = getchar();
                tape[p] = c == EOF ? 0 : (unsigned char)c;
                break;
            }
            case '[':
                if (!tape[p]) ip = jump[ip];
                break;
            case ']':
                if (tape[p]) ip = jump[ip];
                break;
        }
    }
}
