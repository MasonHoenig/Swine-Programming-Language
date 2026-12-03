#include "Driver/Driver.h"

#include <string>
#include <iostream>

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::cerr << "Usage: " << (argc > 0 && argv[0] ? argv[0] : "compiler")
            << " <input_file.swi>\n";
        return 1;
    }

    try
    {
        RunCompiler(argv[1]);
    }
    catch (const std::exception& exception)
    {
        std::cout << exception.what() << std::endl;
        return 1;
    }

    return 0;
}