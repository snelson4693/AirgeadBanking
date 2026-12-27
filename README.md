# Airgead Banking

Airgead Banking is a C++ investment calculator I built to help users see how their money could grow over time using compound interest. The program takes their starting investment, monthly deposits, annual interest rate, and number of years to calculate how much they could potentially save. It also compares what happens when somebody adds money every month versus just letting their original investment grow.

## Features

- Calculate investment growth using monthly compound interest.
- Compare investments with and without monthly deposits.
- Display yearly balances and interest earned.
- Validate user input to prevent invalid calculations.
- Allow users to review their investment information before displaying the results.
- Organize calculations and reporting using an object oriented design.

## Technologies Used

- C++17
- Visual Studio Code
- Object Oriented Programming
- C++ Standard Library
- Input Validation
- Financial Calculations

## Project Files

- `main.cpp` handles starting the application and catching unexpected errors.
- `InvestmentCalculator.h` defines the calculator class and its functions.
- `InvestmentCalculator.cpp` handles user input, compound interest calculations, and yearly reports.

## How to Run

Download the repository and open the folder in Visual Studio Code.

Make sure you have a C++ compiler such as g++ installed.

Compile the program using:

```powershell
g++ -std=c++17 main.cpp InvestmentCalculator.cpp -o AirgeadBanking.exe
```

Run the program using:

```powershell
.\AirgeadBanking.exe
```

Once the application starts, enter your investment information and follow the instructions displayed in the terminal.

## Example Calculation

The following example shows how much a starting investment of $1 could grow over five years with a 5% annual interest rate.

| Investment Details | Amount |
|---|---|
| Initial Investment | $1.00 |
| Monthly Deposit | $50.00 |
| Annual Interest | 5% |
| Number of Years | 5 |

**Results after five years:**

Without monthly deposits: **$1.28**

With monthly deposits: **$3,415.76**

The difference shows how much regularly contributing to an investment can affect its growth over time.

## Project Reflection

The whole idea behind this program was to help people get a better understanding of how their money could grow over time. Instead of somebody having to sit there and figure out all the calculations themselves, the program handles that for them. One thing I think I did pretty well was keeping everything organized using separate files and an InvestmentCalculator class. This made it easier to keep the calculations separate from the rest of the program.

To be honest, one of the more challenging parts was making sure the interest calculations worked correctly, especially when adding monthly deposits into the mix. I worked through it by testing the program in Visual Studio Code and comparing the results with the example calculations. One thing I would like to improve later on is adding actual graphs so users can see how their investments grow instead of just looking at numbers. I also think adding more investment options would make the program a lot more useful.

One thing I learned from building this was how important it is to keep everything organized instead of just throwing all the code into one file. I used separate functions for getting user information, checking the inputs, calculating the interest, and displaying the results. I also added comments throughout the code so it's easier to understand what's going on. I'm still learning C++, but I can definitely see myself using these same skills when building bigger programs in the future. Especially when it comes to creating software that's easy to maintain and improve without having to start all over again.
