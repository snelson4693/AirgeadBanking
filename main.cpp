
/*
 * Program: Airgead Banking
 * Developer: Shahdee S. Nelson
 * Date: November 29, 2026
 * Description:
 * This program helps users see how their
 * investments grow over time with compound
 * interest, both with and without monthly deposits.
 */


#include "InvestmentCalculator.h"
#include <iostream>
#include <exception>

using namespace std;

int main() {

    // Starting up the investment calculator.
    try {
        InvestmentCalculator calculator;
        calculator.run();
    }
    catch (const exception& error) {

        // If something goes wrong, show the error instead of crashing.
        cerr << "Program couldn't finish: " << error.what() << endl;
        return 1;
    }

    return 0;
}
