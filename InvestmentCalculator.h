
#ifndef AIRGEAD_BANKING_INVESTMENT_CALCULATOR_H_
#define AIRGEAD_BANKING_INVESTMENT_CALCULATOR_H_

#include <string>
#include <vector>

class InvestmentCalculator {
public:
    void run();

private:
    struct YearlyResult {
        int year;
        double yearEndBalance;
        double yearEndInterest;
    };

    double m_initialInvestment = 0.0;
    double m_monthlyDeposit = 0.0;
    double m_annualInterestRate = 0.0;
    int m_numberOfYears = 0;

    double readAmount(const std::string& t_prompt,
                      bool t_requirePositive) const;

    int readNumberOfYears() const;

    void collectInput();
    void showInputSummary() const;

    std::vector<YearlyResult> calculateGrowth(
        double t_monthlyDeposit) const;

    void showReport(const std::string& t_heading,
                    double t_monthlyDeposit) const;
};

#endif
