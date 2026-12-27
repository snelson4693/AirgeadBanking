
#include "InvestmentCalculator.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

namespace {
    constexpr int MONTHS_PER_YEAR = 12;
    constexpr double PERCENT_DIVISOR = 100.0;
}

// Checking the numbers so the program doesn't use invalid input.
double InvestmentCalculator::readAmount(
    const string& t_prompt, bool t_requirePositive) const {

    string entry;
    double value = 0.0;
    char extra = '\0';

    while (true) {
        cout << t_prompt;

        if (!getline(cin, entry)) {
            throw runtime_error("Input was closed.");
        }

        istringstream input(entry);

        // If someone enters letters or extra stuff, they gotta try again.
        if (!(input >> value) || (input >> extra) || !isfinite(value)) {
            cout << "Please enter a valid number." << endl;
            continue;
        }

        // Making sure the amount isn't negative or zero when it shouldn't be.
        if ((t_requirePositive && value <= 0.0) ||
            (!t_requirePositive && value < 0.0)) {

            cout << "Please enter an allowed positive amount." << endl;
            continue;
        }

        return value;
    }
}

// Making sure the years entered are whole numbers.
int InvestmentCalculator::readNumberOfYears() const {

    string entry;
    int years = 0;
    char extra = '\0';

    while (true) {
        cout << "Number of Years: ";

        if (!getline(cin, entry)) {
            throw runtime_error("Input was closed.");
        }

        istringstream input(entry);

        if (!(input >> years) || (input >> extra) || years <= 0) {
            cout << "Please enter a whole number greater than zero."
                 << endl;
            continue;
        }

        return years;
    }
}

// Getting all the investment information from the user.
void InvestmentCalculator::collectInput() {

    cout << "============================================" << endl;
    cout << "       Airgead Banking Investment App       " << endl;
    cout << "============================================" << endl;

    m_initialInvestment = readAmount(
        "Initial Investment Amount: $", true);

    m_monthlyDeposit = readAmount(
        "Monthly Deposit: $", false);

    m_annualInterestRate = readAmount(
        "Annual Interest: %", false);

    m_numberOfYears = readNumberOfYears();
}

// Showing the user what they entered before doing the math.
void InvestmentCalculator::showInputSummary() const {

    cout << endl;
    cout << "============================================" << endl;
    cout << "              Your Input Values             " << endl;
    cout << "============================================" << endl;

    cout << fixed << setprecision(2);

    cout << left << setw(30) << "Initial Investment Amount:"
         << "$" << m_initialInvestment << endl;

    cout << left << setw(30) << "Monthly Deposit:"
         << "$" << m_monthlyDeposit << endl;

    cout << left << setw(30) << "Annual Interest:"
         << m_annualInterestRate << "%" << endl;

    cout << left << setw(30) << "Number of Years:"
         << m_numberOfYears << endl;

    cout << endl << "Press Enter to continue...";

    string unused;
    if (!getline(cin, unused)) {
        throw runtime_error("Input was closed.");
    }
}

// Figuring out how the investment grows each month.
vector<InvestmentCalculator::YearlyResult>
InvestmentCalculator::calculateGrowth(double t_monthlyDeposit) const {

    vector<YearlyResult> results;

    double balance = m_initialInvestment;

    // Breaking the yearly rate down into a monthly rate.
    const double monthlyRate =
        (m_annualInterestRate / PERCENT_DIVISOR) / MONTHS_PER_YEAR;

    // Going through each year one at a time.
    for (int year = 1; year <= m_numberOfYears; ++year) {

        double interestThisYear = 0.0;

        // Each year has 12 months, so we calculate all 12.
        for (int month = 1; month <= MONTHS_PER_YEAR; ++month) {

            // Adding the monthly deposit before calculating interest.
            balance += t_monthlyDeposit;

            // Figuring out how much interest we earned this month.
            const double interestThisMonth = balance * monthlyRate;

            // Adding that interest back into the balance.
            balance += interestThisMonth;

            interestThisYear += interestThisMonth;
        }

        // Saving the results so we can show them in the chart.
        results.push_back({year, balance, interestThisYear});
    }

    return results;
}

// Displaying the yearly balance and earned interest.
void InvestmentCalculator::showReport(
    const string& t_heading, double t_monthlyDeposit) const {

    const vector<YearlyResult> results =
        calculateGrowth(t_monthlyDeposit);

    cout << endl << t_heading << endl;

    cout << left << setw(10) << "Year"
         << right << setw(23) << "Year End Balance"
         << setw(28) << "Year End Earned Interest" << endl;

    cout << string(61, '-') << endl;

    for (const YearlyResult& result : results) {

        ostringstream balanceText;
        ostringstream interestText;

        balanceText << "$" << fixed << setprecision(2)
                    << result.yearEndBalance;

        interestText << "$" << fixed << setprecision(2)
                     << result.yearEndInterest;

        cout << left << setw(10) << result.year
             << right << setw(23) << balanceText.str()
             << setw(28) << interestText.str() << endl;
    }
}

// Running both calculations so we can compare the results.
void InvestmentCalculator::run() {

    collectInput();
    showInputSummary();

    // First showing what happens without putting in more money.
    showReport(
        "Balance and Interest Without Additional Monthly Deposits",
        0.0);

    // Now showing how much more we earn with monthly deposits.
    ostringstream heading;

    heading << "Balance and Interest With Additional $"
            << fixed << setprecision(2) << m_monthlyDeposit
            << " Monthly Deposits";

    showReport(heading.str(), m_monthlyDeposit);
}
