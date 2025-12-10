#include <iostream>
#include <fstream>
#include <string>
#include <cmath>

struct Token {
    char prefix;
    int value;
};

Token parseLR(const std::string& s) {
    
    char direction = s[0];
    unsigned long value = std::stoul(s.substr(1));
    
    return Token{direction, value};
}

int main()
{
    // open file
    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "Error opening file." << std::endl;
        return 1;
    }

    // dial starts at 50
    int dialNumber = 50;

    std::string fileLine = "";
    Token t1;
    
    int passwordTally = 0;
    while(file >> fileLine) {
        // parse the token
        t1 = parseLR(fileLine);
        int val = t1.value;
        char dir = t1.prefix;

        int quotient = val / 100;
        int remainder = val % 100;

        int endpoint = 0;

        if(dir == 'R') {
            if(dialNumber + remainder >= 100) endpoint = 1;
            dialNumber = (dialNumber + remainder) % 100;
        } else {
            if (dialNumber > 0 && dialNumber - remainder <= 0) endpoint = 1;
            dialNumber = (dialNumber - remainder) % 100;
            if (dialNumber < 0) dialNumber += 100;
        }

        passwordTally += quotient + endpoint;
    }

    std::cout << "final password tally: " << passwordTally << std::endl;

	return 0;
}