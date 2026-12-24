#include <iostream>
#include <string>
#include <cmath>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <cctype>
using namespace std;

// Malaysia Housing Loan Eligibility Simulator
// Educational project only. This is NOT an official bank approval system.
// Bank criteria can change. Always verify the latest Product Disclosure Sheet.

struct BankOption {
    string name;
    int minimumAge;
    int maximumAgeAtEnd;
    int maximumTenure;
    double maximumFinancingPercent;
    bool hasMinimumIncome;
    double minimumIncome;
    bool firstHomeOnly;
    double minimumPropertyPrice;
    double maximumPropertyPrice;
};

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

double getPositiveNumber(const string& prompt, bool allowZero = false) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && (allowZero ? value >= 0 : value > 0)) {
            clearInput();
            return value;
        }
        cout << "Invalid amount. Please try again.\n";
        clearInput();
    }
}

int getInteger(const string& prompt, int minValue, int maxValue) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minValue && value <= maxValue) {
            clearInput();
            return value;
        }
        cout << "Invalid input. Please enter a number between "
             << minValue << " and " << maxValue << ".\n";
        clearInput();
    }
}

bool getYesNo(const string& prompt) {
    char answer;
    while (true) {
        cout << prompt << " (Y/N): ";
        if (cin >> answer) {
            clearInput();
            answer = static_cast<char>(toupper(static_cast<unsigned char>(answer)));
            if (answer == 'Y') return true;
            if (answer == 'N') return false;
        } else {
            clearInput();
        }
        cout << "Please enter Y or N.\n";
    }
}

int main() {
    const double DSR_SCREENING_LIMIT = 60.0; // Project assumption, NOT a universal bank rule.

    // Illustrative product profiles based on publicly stated product features.
    // Interest/profit rates are entered by the user because rates change and depend on the offer.
    BankOption banks[] = {
        {"CIMB Home Loan", 18, 70, 35, 95.0, false, 0, false, 0, 0},
        {"BSN MyHome", 21, 70, 35, 95.0, false, 0, false, 0, 0},
        {"BSN MyFirstHome", 18, 70, 35, 100.0, true, 1500, true, 25000, 300000}
    };
    const int BANK_COUNT = 3;

    cout << fixed << setprecision(2);
    cout << "==================================================================================================\n";
    cout << "       MALAYSIA HOUSING LOAN APPLICATION SIMULATOR\n";
    cout << "==================================================================================================\n";
    cout << "For educational use only. Results are estimates, not bank approval.\n\n";

    cout << "Select a housing loan product:\n";
    for (int i = 0; i < BANK_COUNT; i++) {
        cout << " " << i + 1 << ". " << banks[i].name << "\n";
    }

    int choice = getInteger("Enter your choice (1-3): ", 1, BANK_COUNT);
    BankOption selectedBank = banks[choice - 1];

    cout << "\nSelected product: " << selectedBank.name << "\n";
    cout << "Minimum applicant age: " << selectedBank.minimumAge << "\n";
    cout << "Maximum age at end of financing: " << selectedBank.maximumAgeAtEnd << "\n";
    cout << "Maximum tenure: " << selectedBank.maximumTenure << " years\n";
    cout << "Maximum financing margin used in this simulator: "
         << selectedBank.maximumFinancingPercent << "%\n";
    if (selectedBank.hasMinimumIncome) {
        cout << "Published minimum monthly income: RM "
             << selectedBank.minimumIncome << "\n";
    }
    if (selectedBank.firstHomeOnly) {
        cout << "Special condition: Malaysian citizen and first home only.\n";
        cout << "Eligible property price range: RM "
             << selectedBank.minimumPropertyPrice << " - RM "
             << selectedBank.maximumPropertyPrice << "\n";
    }

    string applicantName;
    cout << "\nEnter applicant name: ";
    getline(cin, applicantName);

    int age = getInteger("Enter age: ", 18, 100);
    bool malaysianCitizen = getYesNo("Are you a Malaysian citizen?");
    bool firstHome = getYesNo("Is this your first home purchase?");

    double monthlyNetIncome = getPositiveNumber("Enter monthly net income (RM): ");
    double existingCommitments = getPositiveNumber(
        "Enter existing monthly debt commitments (RM): ", true);

    double propertyPrice = getPositiveNumber("Enter property price (RM): ");
    double requestedLoan = getPositiveNumber("Enter requested loan amount (RM): ");
    double annualRate = getPositiveNumber(
        "Enter annual interest/profit rate (%) for estimation: ");
    int tenure = getInteger("Enter financing tenure (years): ", 1, 40);

    // Basic product eligibility checks
    bool eligible = true;
    string reasons = "";

    if (age < selectedBank.minimumAge) {
        eligible = false;
        reasons += "- Applicant is below the product's minimum age.\n";
    }

    if (age + tenure > selectedBank.maximumAgeAtEnd) {
        eligible = false;
        reasons += "- Applicant's age at the end of financing exceeds the product limit.\n";
    }

    if (tenure > selectedBank.maximumTenure) {
        eligible = false;
        reasons += "- Financing tenure exceeds this product's maximum tenure.\n";
    }

    if (selectedBank.hasMinimumIncome && monthlyNetIncome < selectedBank.minimumIncome) {
        eligible = false;
        reasons += "- Monthly income is below the published minimum income for this product.\n";
    }

    if (selectedBank.firstHomeOnly && !malaysianCitizen) {
        eligible = false;
        reasons += "- This product requires the applicant to be a Malaysian citizen.\n";
    }

    if (selectedBank.firstHomeOnly && !firstHome) {
        eligible = false;
        reasons += "- This product is for first-home buyers only.\n";
    }

    if (selectedBank.minimumPropertyPrice > 0 &&
        (propertyPrice < selectedBank.minimumPropertyPrice ||
         propertyPrice > selectedBank.maximumPropertyPrice)) {
        eligible = false;
        reasons += "- Property price is outside this product's stated price range.\n";
    }

    if (requestedLoan > propertyPrice) {
        eligible = false;
        reasons += "- Requested loan cannot be higher than the property price.\n";
    }

    double ltv = (requestedLoan / propertyPrice) * 100.0;
    if (ltv > selectedBank.maximumFinancingPercent) {
        eligible = false;
        reasons += "- Requested financing exceeds the product's stated financing margin.\n";
    }

    // Monthly instalment calculation (reducing-balance formula)
    int totalMonths = tenure * 12;
    double monthlyRate = (annualRate / 100.0) / 12.0;
    double monthlyRepayment;

    if (monthlyRate > 0) {
        double factor = pow(1.0 + monthlyRate, totalMonths);
        monthlyRepayment = requestedLoan * monthlyRate * factor / (factor - 1.0);
    } else {
        monthlyRepayment = requestedLoan / totalMonths;
    }

    double totalRepayment = monthlyRepayment * totalMonths;
    double totalInterest = totalRepayment - requestedLoan;
    double downPayment = propertyPrice - requestedLoan;
    double downPaymentPercent = (downPayment / propertyPrice) * 100.0;

    double dsr = ((existingCommitments + monthlyRepayment) / monthlyNetIncome) * 100.0;
    double maximumAffordableRepayment =
        (monthlyNetIncome * (DSR_SCREENING_LIMIT / 100.0)) - existingCommitments;

    string riskLevel;
    string recommendation;

    if (dsr > DSR_SCREENING_LIMIT) {
        riskLevel = "High - exceeds simulator DSR screening limit";
        recommendation = "Not eligible under this simulator's DSR assumption";
        eligible = false;
        reasons += "- Total DSR exceeds the simulator's 60% screening assumption.\n";
    } else if (!eligible) {
        riskLevel = "High - product criteria not met";
        recommendation = "Does not meet one or more selected product criteria";
    } else if (dsr <= 40.0) {
        riskLevel = "Lower DSR range";
        recommendation = "Potentially eligible - subject to bank assessment";
    } else {
        riskLevel = "Moderate DSR range";
        recommendation = "Further bank assessment required";
    }

    // Assessment report
    cout << "\n\n==================================================================================================\n";
    cout << "                 APPLICATION ASSESSMENT REPORT\n";
    cout << "==================================================================================================\n";
    cout << "   FINAL VERDICT: "
         << (eligible ? "LIKELY ELIGIBLE (PASS)" : "NOT ELIGIBLE (FAIL)") << "\n";
    cout << "==================================================================================================\n";
    cout << left;
    cout << setw(42) << "Applicant name" << ": " << applicantName << "\n";
    cout << setw(42) << "Selected bank/product" << ": " << selectedBank.name << "\n";
    cout << setw(42) << "Age" << ": " << age << "\n";
    cout << setw(42) << "Malaysian citizen" << ": " << (malaysianCitizen ? "Yes" : "No") << "\n";
    cout << setw(42) << "First-home buyer" << ": " << (firstHome ? "Yes" : "No") << "\n";
    cout << setw(42) << "Monthly net income" << ": RM " << monthlyNetIncome << "\n";
    cout << setw(42) << "Existing monthly commitments" << ": RM " << existingCommitments << "\n";
    cout << "\n";

    cout << setw(42) << "Property price" << ": RM " << propertyPrice << "\n";
    cout << setw(42) << "Requested loan amount" << ": RM " << requestedLoan << "\n";
    if (requestedLoan > propertyPrice) {
        cout << setw(42) << "Estimated down payment" << ": N/A (loan exceeds property price)\n";
        cout << setw(42) << "Down payment percentage" << ": N/A\n";
    } else {
        cout << setw(42) << "Estimated down payment" << ": RM " << downPayment << "\n";
        cout << setw(42) << "Down payment percentage" << ": " << downPaymentPercent << "%\n";
    }
    cout << setw(42) << "Loan-to-value ratio (LTV)" << ": " << ltv << "%\n";
    cout << "\n";

    cout << setw(42) << "Annual interest/profit rate" << ": " << annualRate << "%\n";
    cout << setw(42) << "Financing tenure" << ": " << tenure << " years\n";
    cout << setw(42) << "Total instalments" << ": " << totalMonths << " months\n";
    cout << setw(42) << "Estimated monthly instalment" << ": RM " << monthlyRepayment << "\n";
    cout << setw(42) << "Estimated total repayment" << ": RM " << totalRepayment << "\n";
    cout << setw(42) << "Estimated total interest/profit" << ": RM " << totalInterest << "\n";
    cout << "\n";

    cout << setw(42) << "Debt Service Ratio (DSR)" << ": " << dsr << "%\n";
    cout << setw(42) << "Simulator DSR screening limit" << ": "
         << DSR_SCREENING_LIMIT << "%\n";
    cout << setw(42) << "Estimated remaining instalment capacity" << ": RM "
         << max(0.0, maximumAffordableRepayment) << "\n";
    cout << setw(42) << "Risk assessment" << ": " << riskLevel << "\n";
    cout << setw(42) << "System recommendation" << ": " << recommendation << "\n";

    if (!reasons.empty()) {
        cout << "\nReasons / notes:\n" << reasons;
    }

    cout << "\nIMPORTANT NOTES:\n";
    cout << "1. The DSR limit of 60% is a project screening assumption, not a universal Malaysian bank rule.\n";
    cout << "2. The rate entered by the user is for estimation; actual rates/profit rates may change.\n";
    cout << "3. Actual approval depends on the bank's full credit assessment, CCRIS/CTOS,\n";
    cout << "   income documents, property valuation and product terms.\n";
    cout << "4. Financing margin may include fees or takaful/insurance depending on the product.\n";
    cout << "5. This program does not guarantee loan approval.\n";
    cout << "==================================================================================================\n";

    return 0;
}