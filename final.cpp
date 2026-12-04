#include <iostream>
#include <cmath>
#include <numbers>
#include <string>
#include <vector>
using namespace std;

// Scientific Calculator class
class Calculator {
public:

    // Display calculator menu (options stored in a vector)
    void displayMenu() {
        const vector<string> options = { "Addition", "Subtraction", "Multiplication",
                                         "Division", "Square Root", "Power",
                                         "Trigonometric Functions", "Logarithmic Functions" };

        cout << "\n=== Scientific Calculator ===" << endl;
        for (size_t i = 0; i < options.size(); i++) {
            if (i == 4) {
                cout << "--- Scientific ---" << endl;
            }
            cout << i + 1 << ". " << options[i] << endl;
        }
        cout << "0. Exit" << endl;
    }

    // Display trig submenu (options stored in a vector)
    void displayTrigMenu() {
        const vector<string> options = { "Sine", "Cosine", "Tangent",
                                         "Arcsine", "Arccosine", "Arctangent" };

        cout << "\n--- Trigonometric Functions (degrees) ---" << endl;
        for (size_t i = 0; i < options.size(); i++) {
            cout << i + 1 << ". " << options[i] << endl;
        }
        cout << "0. Back to Main Menu" << endl;
    }

    // Display log submenu (options stored in a vector)
    void displayLogMenu() {
        const vector<string> options = { "Natural Log (ln)", "Log base 10", "Log base b" };

        cout << "\n--- Logarithmic Functions ---" << endl;
        for (size_t i = 0; i < options.size(); i++) {
            cout << i + 1 << ". " << options[i] << endl;
        }
        cout << "0. Back to Main Menu" << endl;
    }

    // Addition function
    double add(double a, double b) {
        return a + b;
    }

    // Subtraction function
    double subtract(double a, double b) {
        return a - b;
    }

    // Multiplication function
    double multiply(double a, double b) {
        return a * b;
    }

    // Division function
    double divide(double a, double b) {
        return a / b;
    }

    // Scientific functions
    double squareRoot(double a) {
        return sqrt(a);
    }

    double power(double a, double b) {
        return pow(a, b);
    }
    double toRadians(double degrees) {
        return degrees * numbers::pi / 180;
    }
    double toDegrees(double radians) {
        return radians * 180 / numbers::pi;
    }
    double sine(double degrees) {
        return sin(toRadians(degrees));
    }
    double cosine(double degrees) {
        return cos(toRadians(degrees));
    }
    double tangent(double degrees) {
        return tan(toRadians(degrees));
    }
    double arcsine(double x) {
        return toDegrees(asin(x));
    }
    double arccosine(double x) {
        return toDegrees(acos(x));
    }
    double arctangent(double x) {
        return toDegrees(atan(x));
    }
    double naturalLog(double x) {
        return log(x);
    }
    double logBase10(double x) {
        return log10(x);
    }
    double logBase(double x, double base) {
        return log(x) / log(base);
    }
};
void clearInput() {
    cin.clear();
    cin.ignore(10000, '\n');
}

bool readChoice(int* choice) {
    cout << "\nEnter your choice: ";
    cin >> *choice;
    if (cin.fail()) {
        cout << "Invalid input, please enter a number." << endl;
        clearInput();
        return false;
    }
    return true;
}
bool readNumber(const string& prompt, double* value) {
    cout << prompt;
    cin >> *value;

    if (cin.fail()) {
        cout << "Invalid number." << endl;
        clearInput();
        return false;
    }
    return true;
}
void trigMenu(Calculator* calculator) {
    int choice;
    double num;

    while (true) {
        calculator->displayTrigMenu();

        if (!readChoice(&choice)) {
            continue;
        }
        if (choice == 0) {
            return;
        }
        if (choice < 1 || choice > 6) {
            cout << "Invalid input please try again." << endl;
            continue;
        }
        string prompt;
        if (choice <= 3) {
            prompt = "Enter angle in degrees: ";
        }
        else {
            prompt = "Enter value: ";
        }
        if (!readNumber(prompt, &num)) {
            continue;
        }

        switch (choice) {

        case 1:
            cout << "sin(" << num << "deg) = " << calculator->sine(num) << endl;
            break;

        case 2:
            cout << "cos(" << num << "deg) = " << calculator->cosine(num) << endl;
            break;
        case 3:
            if (fabs(calculator->cosine(num)) < 1e-10) {
                cout << "Error: tan(" << num << "deg) is undefined" << endl;
            }
            else {
                cout << "tan(" << num << "deg) = " << calculator->tangent(num) << endl;
            }
            break;
        case 4:
            if (num < -1 || num > 1) {
                cout << "Error: arcsin value must be between -1 and 1" << endl;
            }
            else {
                cout << "arcsin(" << num << ") = " << calculator->arcsine(num) << "deg" << endl;
            }
            break;
        case 5:
            if (num < -1 || num > 1) {
                cout << "Error: arccos value must be between -1 and 1" << endl;
            }
            else {
                cout << "arccos(" << num << ") = " << calculator->arccosine(num) << "deg" << endl;
            }
            break;
        case 6:
            cout << "arctan(" << num << ") = " << calculator->arctangent(num) << "deg" << endl;
            break;
        }
    }
}

void logMenu(Calculator* calculator) {
    int choice;
    double num, base;

    while (true) {
        calculator->displayLogMenu();
        if (!readChoice(&choice)) {
            continue;
        }
        if (choice == 0) {
            return;
        }
        if (choice < 1 || choice > 3) {
            cout << "Invalid input please try again." << endl;
            continue;
        }
        if (!readNumber("Enter number: ", &num)) {
            continue;
        }
        if (num <= 0) {
            cout << "Error: log is only defined for positive numbers." << endl;
            continue;
        }

        switch (choice) {

        case 1:
            cout << "ln(" << num << ") = " << calculator->naturalLog(num) << endl;
            break;
        case 2:
            cout << "log10(" << num << ") = " << calculator->logBase10(num) << endl;
            break;
        case 3:
            if (!readNumber("Enter log base: ", &base)) {
                break;
            }
            if (base <= 0 || base == 1) {
                cout << "Error: Base must be positive and not equal to 1." << endl;
            }
            else {
                cout << "log_" << base << "(" << num << ") = " << calculator->logBase(num, base) << endl;
            }
            break;
        }
    }
}

int main() {

    Calculator calculator;

    int choice;
    double num1, num2;


    while (true) {

        calculator.displayMenu();

        if (!readChoice(&choice)) {
            continue;
        }

        // Exit calculator
        if (choice == 0) {
            cout << "Exiting calculator..." << endl;
            break;
        }

        if (choice == 7) {
            trigMenu(&calculator);
            continue;
        }
        if (choice == 8) {
            logMenu(&calculator);
            continue;
        }

        if (choice < 1 || choice > 8) {
            cout << "Invalid option. Try again." << endl;
            continue;
        }
        if (choice == 5) {
            if (!readNumber("Enter number: ", &num1)) {
                continue;
            }
            if (num1 < 0) {
                cout << "Error: cannot take the square root of a negative number." << endl;
            }
            else {
                cout << "Result: " << calculator.squareRoot(num1) << endl;
            }
            continue;
        }
        // Get two numbers

        string firstPrompt;
        string secondPrompt;
        if (choice == 6) {
            firstPrompt = "Enter base: ";
            secondPrompt = "Enter exponent: ";
        }
        else {
            firstPrompt = "Enter first number: ";
            secondPrompt = "Enter second number: ";
        }

        if (!readNumber(firstPrompt, &num1)) {
            continue;
        }
        if (!readNumber(secondPrompt, &num2)) {
            continue;
        }

        // Perform selected calculation
        switch (choice) {

        case 1:
            cout << "Result: "
                << calculator.add(num1, num2) << endl;
            break;

        case 2:
            cout << "Result: "
                << calculator.subtract(num1, num2) << endl;
            break;

        case 3:
            cout << "Result: "
                << calculator.multiply(num1, num2) << endl;
            break;

        case 4:
            if (num2 == 0) {
                cout << "Error: Cannot divide by zero." << endl;
            }
            else {
                cout << "Result: "
                    << calculator.divide(num1, num2) << endl;
            }
            break;
        case 6:
            cout << "Result: " << calculator.power(num1, num2)
