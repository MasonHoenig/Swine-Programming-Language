#pragma once
#include <iostream>
#include <string>
#include <vector>
struct testReturn{ // Structs are just C++'s way of allowing function to return multiple values. In this case, I just needed it to return two separate ints and a vector.
    int passed = 0; //The number of tests passed
    int failed = 0; // The number of tests failed
    std::vector<std::string> errorMessages;
};