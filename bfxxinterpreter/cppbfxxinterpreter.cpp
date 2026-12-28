/**
 * Интерпретатор, основанный на C коде преподавателя
 *
 */

#include <fstream>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>

enum
{
    TAPE_SIZE = 30000
};

struct DTI  // data to interprete
{
    std::string code;
    size_t ptr = 0;
    size_t ip = 0;
    unsigned char tape[TAPE_SIZE]{0};
};

std::string readCodeFromFile(const std::string& filename)
{
    std::ifstream file(filename, std::ios::binary);
    if (!file) throw std::runtime_error("Unable to open file: " + filename);

    std::ostringstream ss;
    ss << file.rdbuf();
    if (file.bad()) throw std::runtime_error("Error reading file: " + filename);

    return ss.str();
}

void interpret(DTI data)
{
    while (data.ip < data.code.size())
    {
        switch (data.code[data.ip])
        {
            case '.':
                putchar(data.tape[data.ptr]);
                break;
            case ',':
            {
                int c = getchar();
                data.tape[data.ptr] = (c == EOF) ? 0 : (unsigned char)c;
                break;
            }
            case '+':
                data.tape[data.ptr]++;
                break;
            case '-':
                data.tape[data.ptr]--;
                break;
            case '>':
                if (data.ptr + 1 >= TAPE_SIZE)
                    throw std::runtime_error("Tape pointer out of bounds\n");
                data.ptr++;
                break;
            case '<':
                if (data.ptr == 0)
                    throw std::runtime_error("Tape pointer out of bounds\n");
                data.ptr--;
                break;
            case '[':
                if (data.tape[data.ptr] == 0)
                {
                    size_t depth = 1;
                    while (depth != 0)
                    {
                        if (data.ip++ >= data.code.size())
                            throw std::runtime_error("Unmatched '['\n");
                        if (data.code[data.ip] == '[')
                            depth++;
                        else if (data.code[data.ip] == ']')
                            depth--;
                    }
                }
                break;
            case ']':
                if (data.tape[data.ptr] != 0)
                {
                    size_t depth = 1;
                    while (depth != 0)
                    {
                        if (data.ip == 0)
                            throw std::runtime_error("Unmatched ']'\n");
                        data.ip--;
                        if (data.code[data.ip] == ']')
                            depth++;
                        else if (data.code[data.ip] == '[')
                            depth--;
                    }
                }
                break;
            default:
                break;
        }
        data.ip++;
    }
}

int main(int argc, char** argv)
{
    if (argc < 2)
    {
        throw std::runtime_error(std::string("usage: ") + argv[0] +
                                 " PROGRAM.bf\n");
    }
    std::string BFXCode = readCodeFromFile(argv[1]);

    DTI data;
    data.code = BFXCode;
    interpret(data);

    return 0;
}