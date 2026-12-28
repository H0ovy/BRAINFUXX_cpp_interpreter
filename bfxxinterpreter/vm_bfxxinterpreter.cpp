#include <cstdio>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>

struct Instr
{
    char op;
    long arg;
    size_t jump;
};

int main(int argc, char** argv)
{
    if (argc < 2) throw std::runtime_error("usage: program PROGRAM.bf\n");
    std::ifstream f(argv[1], std::ios::binary);
    if (!f)
        throw std::runtime_error("Unable to open file: " +
                                 std::string(argv[1]));
    std::string src((std::istreambuf_iterator<char>(f)),
                    std::istreambuf_iterator<char>());

    std::vector<Instr> prog;
    std::vector<size_t> stack;
    for (char c : src)
    {
        if (c == '+' || c == '-' || c == '<' || c == '>')
        {
            long d = (c == '+' || c == '>') ? 1 : -1;
            char op = (c == '+' || c == '-') ? '+' : '>';
            if (!prog.empty() && prog.back().op == op)
                prog.back().arg += d;
            else
                prog.push_back({op, d, 0});
        }
        else if (c == '.' || c == ',')
            prog.push_back({c, 0, 0});
        else if (c == '[')
        {
            stack.push_back(prog.size());
            prog.push_back({'[', 0, 0});
        }
        else if (c == ']')
        {
            if (stack.empty()) throw std::runtime_error("Unmatched ']'\n");
            size_t open = stack.back();
            stack.pop_back();
            prog[open].jump = prog.size();
            prog.push_back({']', 0, open + 1});
        }
    }
    if (!stack.empty()) throw std::runtime_error("Unmatched '['\n");

    unsigned char tape[30000]{};
    long p = 0;
    size_t ip = 0;
    while (ip < prog.size())
    {
        const Instr& in = prog[ip++];
        switch (in.op)
        {
            case '+':
                tape[p] = (unsigned char)(tape[p] + in.arg);
                break;
            case '>':
                p += in.arg;
                if (p < 0 || p >= 30000)
                    throw std::runtime_error("Tape pointer out of bounds\n");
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
                if (!tape[p]) ip = in.jump + 1;
                break;
            case ']':
                if (tape[p]) ip = in.jump;
                break;
        }
    }
}
