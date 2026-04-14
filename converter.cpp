#include <iostream>
#include <string>
#include <algorithm>
#include <map>

using namespace std;

class BaseConverter {
private:
    const string HEX_CHARS = "0123456789ABCDEF";

    string removeWhitespace(string input) {
        input.erase(remove_if(input.begin(), input.end(), ::isspace), input.end());
        return input;
    }

public:
    // Generic Decimal to any Base (2-16)
    string decimalToBase(long long number, int base) {
        if (number == 0) return "0"; 
        string result = "";
        while (number > 0) {
            result = HEX_CHARS[number % base] + result;
            number /= base;
        }
        return result;
    }

    // Generic any Base to Decimal (2-16)
    long long baseToDecimal(string input, int base) {
        input = removeWhitespace(input);
        long long decimal = 0;
        long long power = 1;

        for (int i = input.length() - 1; i >= 0; i--) {
            size_t pos = HEX_CHARS.find(toupper(input[i]));
            if (pos == string::npos || (int)pos >= base) return -1;
            decimal += pos * power;
            power *= base;
        }
        return decimal;
    }

    // String to Number helper
    long long parseDecimal(string input) {
        try {
            return stoll(removeWhitespace(input));
        } catch (...) {
            return -1;
        }
    }
};

void printHelp() {
    cout << "Usage: converter [FLAG] DATA\n"
         << "Flags:\n"
         << "  --decimal-to-binary   Convert decimal to binary\n"
         << "  --binary-to-decimal   Convert binary to decimal\n"
         << "  --decimal-to-hex      Convert decimal to hexadecimal\n"
         << "  --hex-to-decimal      Convert hexadecimal to decimal\n"
         << "  --decimal-to-octal    Convert decimal to octal\n"
         << "  --octal-to-decimal    Convert octal to decimal\n"
         << "  --help                Show this help message\n\n"
         << "If no arguments are provided, the program enters interactive mode.\n";
}

int main(int argc, char *argv[]) {
    BaseConverter conv;

    if (argc > 1) {
        string flag = argv[1];
        if (flag == "--help") { printHelp(); return 0; }
        if (argc < 3) { cout << "Error: Missing data\n"; return 1; }

        string data = argv[2];
        if (flag == "--decimal-to-binary") {
            long long n = conv.parseDecimal(data);
            if (n != -1) cout << conv.decimalToBase(n, 2) << endl;
            else cout << "Invalid Input\n";
        } else if (flag == "--binary-to-decimal") {
            long long n = conv.baseToDecimal(data, 2);
            if (n != -1) cout << n << endl;
            else cout << "Invalid Input\n";
        } else if (flag == "--decimal-to-hex") {
            long long n = conv.parseDecimal(data);
            if (n != -1) cout << conv.decimalToBase(n, 16) << endl;
            else cout << "Invalid Input\n";
        } else if (flag == "--hex-to-decimal") {
            long long n = conv.baseToDecimal(data, 16);
            if (n != -1) cout << n << endl;
            else cout << "Invalid Input\n";
        } else if (flag == "--decimal-to-octal") {
            long long n = conv.parseDecimal(data);
            if (n != -1) cout << conv.decimalToBase(n, 8) << endl;
            else cout << "Invalid Input\n";
        } else if (flag == "--octal-to-decimal") {
            long long n = conv.baseToDecimal(data, 8);
            if (n != -1) cout << n << endl;
            else cout << "Invalid Input\n";
        } else {
            cout << "Unknown flag\n";
            return 1;
        }
        return 0;
    }

    string input = "";
    int choice = -1;
    cout << "Initial Input: ";
    getline(cin, input);

    while (choice != 7) {
        cout << "\nCurrent Input: " << input << "\n"
             << "(0) Input Again\n(1) Dec -> Bin\n(2) Bin -> Dec\n(3) Dec -> Hex\n"
             << "(4) Hex -> Dec\n(5) Dec -> Oct\n(6) Oct -> Dec\n(7) Exit\nChoice: ";

        if (!(cin >> choice)) { cin.clear(); string g; cin >> g; continue; }

        if (choice == 0) { cout << "New Input: "; cin >> input; }
        else if (choice >= 1 && choice <= 6) {
            long long res;
            string sRes;
            bool ok = true;
            if (choice == 1) sRes = conv.decimalToBase(conv.parseDecimal(input), 2);
            else if (choice == 2) res = conv.baseToDecimal(input, 2);
            else if (choice == 3) sRes = conv.decimalToBase(conv.parseDecimal(input), 16);
            else if (choice == 4) res = conv.baseToDecimal(input, 16);
            else if (choice == 5) sRes = conv.decimalToBase(conv.parseDecimal(input), 8);
            else if (choice == 6) res = conv.baseToDecimal(input, 8);

            if (choice % 2 == 1) { // Dec to Base
                if (conv.parseDecimal(input) == -1) cout << "Error!\n";
                else cout << "Result: " << sRes << endl;
            } else { // Base to Dec
                if (res == -1) cout << "Error!\n";
                else cout << "Result: " << res << endl;
            }
        }
    }
    return 0;
}