# Malaysia Housing Loan Simulator

A console-based **C++ housing loan eligibility simulator** modeled on common Malaysian home-financing rules and illustrative bank product profiles. Users can select a housing loan product, enter their financial details, and receive an estimated eligibility assessment, monthly instalment breakdown, and Debt Service Ratio (DSR) analysis.

> **Disclaimer:** This project is for **educational purposes only** and is **not** an official bank approval system. Actual approval depends on the bank's credit assessment, CCRIS/CTOS records, income documents, property valuation, and latest Product Disclosure Sheet (PDS).

---

## Features

- **Product Selection:** Choose from 3 illustrative Malaysian housing loan profiles (`CIMB Home Loan`, `BSN MyHome`, `BSN MyFirstHome`).
- **Input Validation:** Handles invalid data types, negative amounts, out-of-range integers, and `Y/N` prompts cleanly.
- **Eligibility Screening:** Checks applicant age, maximum age at end of financing, tenure limit, minimum income, citizenship/first-home criteria, property price range, LTV margin, and DSR limit.
- **Amortization Calculation:** Computes monthly instalment, total repayment, and total interest/profit using the reducing-balance formula.
- **DSR & Risk Assessment:** Evaluates Debt Service Ratio against a 60% screening limit and categorizes risk into lower, moderate, or high ranges.
- **Structured Report:** Displays a formatted summary report with rejection reasons or follow-up assessment notes.

---

## Illustrative Loan Products

| Product | Min Age | Max Age at End | Max Tenure | Max Financing (LTV) | Min Monthly Income | Property Price Range | Special Conditions |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| **CIMB Home Loan** | 18 | 70 | 35 years | 95% | — | — | General housing loan |
| **BSN MyHome** | 21 | 70 | 35 years | 95% | — | — | General housing loan |
| **BSN MyFirstHome** | 18 | 70 | 35 years | 100% | RM 1,500 | RM 25,000 – RM 300,000 | Malaysian citizen & first home only |

*Note: Interest/profit rates are entered manually by the user during runtime because actual bank rates vary and change over time.*

---

## Core Formulas & Assumptions

- **Monthly Instalment (Reducing-Balance Formula):**
  $$M = P \times \frac{r(1 + r)^n}{(1 + r)^n - 1}$$
  where $P$ is the requested loan amount, $r$ is the monthly interest/profit rate (`annualRate / 100 / 12`), and $n$ is the total number of months (`tenure * 12`).

- **Loan-to-Value (LTV) Ratio:**
  $$\text{LTV} = \frac{\text{Requested Loan}}{\text{Property Price}} \times 100\%$$

- **Debt Service Ratio (DSR):**
  $$\text{DSR} = \frac{\text{Existing Monthly Commitments} + \text{Monthly Instalment}}{\text{Monthly Net Income}} \times 100\%$$

- **Simulator DSR Screening Limit:** `60.0%` *(project assumption, not a universal Malaysian bank rule)*
  - **≤ 40%:** Lower DSR range — *Potentially eligible - subject to bank assessment*
  - **> 40% to ≤ 60%:** Moderate DSR range — *Further bank assessment required*
  - **> 60%:** High — *Exceeds simulator DSR screening limit (not eligible)*

---

## Repository Structure

```text
Malaysia_Housing_Loan_Simulator/
├── .gitignore
├── main.cpp
└── README.md
```

---

## Getting Started

### Prerequisites
- A C++ compiler supporting C++11 or later (e.g., `g++`, Clang, or Microsoft Visual Studio)

### Compile and Run (Command Line)

```bash
git clone [https://github.com/KXP-coder/Malaysia_Housing_Loan_Simulator.git](https://github.com/KXP-coder/Malaysia_Housing_Loan_Simulator.git)
cd Malaysia_Housing_Loan_Simulator
g++ -std=c++17 main.cpp -o housing_loan_simulator
```

- **Windows:**
  ```cmd
  housing_loan_simulator.exe
  ```
- **macOS / Linux:**
  ```bash
  ./housing_loan_simulator
  ```

### Run in Visual Studio
1. Open or create a C++ Console App project containing `main.cpp`.
2. Build and run with **Ctrl + F5** (Start Without Debugging) or **F5** (Debug).

---

## Sample Output

Using `CIMB Home Loan` (RM 5,000 net income, RM 500 existing commitments, RM 400,000 property price, RM 360,000 loan, 4.20% p.a., 30 years):

```text
Annual interest/profit rate           : 4.20%
Financing tenure                      : 30 years
Total instalments                     : 360 months
Estimated monthly instalment          : RM 1760.46
Estimated total repayment             : RM 633766.26
Estimated total interest/profit       : RM 273766.26

Debt Service Ratio (DSR)              : 45.21%
Simulator DSR screening limit         : 60.00%
Estimated remaining instalment capacity: RM 2500.00
Risk assessment                       : Moderate DSR range
System recommendation                 : Further bank assessment required
```

---

## Author

- **GitHub:** [@KXP-coder](https://github.com/KXP-coder)
