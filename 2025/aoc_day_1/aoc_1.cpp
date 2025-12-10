#include <iostream>
#include <fstream>
#include <string>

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
    int start = 50;

    std::string fileLine = "";
    Token t1;
    
    int passwordTally = 0;
    while(file >> fileLine) {
        // parse the token
        t1 = parseLR(fileLine);

        // check if we're adding or subtracting
        if(t1.prefix == 'R') {
            if(t1.value >= 100) {
                t1.value = t1.value % 100;
            }

            start += t1.value;

            if(start >= 100) {
                start = start -= 100;
            }
        }

        if(t1.prefix == 'L') {
            if(t1.value >= 100) {
                t1.value = t1.value % 100;
            }

            start -= t1.value;

            if(start < 0) {
                start = start += 100;
            }
        }

        if (start == 0) {
            passwordTally++;
        }
    }

    std::cout << "final password tally: " << passwordTally << std::endl;

	return 0;
}