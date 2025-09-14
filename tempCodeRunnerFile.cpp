#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

class Factorizer {
public:
    
    vector<int> primeFactors(int n) {
        vector<int> factors;
        if (n <= 1) return factors;

        for (int i = 2; i <= n; i++) {
            while (n % i == 0) {
                factors.push_back(i);
                n /= i;
            }
        }
        return factors;
    }

    
    bool isPrime(int n) {
        if (n <= 1) return false;
        vector<int> factors = primeFactors(n);
        return (factors.size() == 1 && factors[0] == n);
    }

    
    bool isComposite(int n) {
        if (n <= 1) return false;
        return !isPrime(n);
    }

    
    string reduce(int numerator, int denominator) {
        if (denominator == 0) {
            throw invalid_argument("Denominator cannot be zero");
        }

        vector<int> numFactors = primeFactors(abs(numerator));
        vector<int> denFactors = primeFactors(abs(denominator));

        
        for (size_t i = 0; i < numFactors.size(); i++) {
            auto it = find(denFactors.begin(), denFactors.end(), numFactors[i]);
            if (it != denFactors.end()) {
                denFactors.erase(it);
                numFactors.erase(numFactors.begin() + i);
                i--; 
            }
        }

        int reducedNum = 1;
        for (int f : numFactors) reducedNum *= f;

        int reducedDen = 1;
        for (int f : denFactors) reducedDen *= f;

        
        if ((numerator < 0 && denominator > 0) || (numerator > 0 && denominator < 0)) {
            reducedNum = -reducedNum;
        }

        if (reducedDen == 1) {
            return to_string(reducedNum);
        } else {
            return to_string(reducedNum) + "/" + to_string(reducedDen);
        }
    }
};

int main() {
    Factorizer factorizer;


    vector<int> factors9 = factorizer.primeFactors(9);   // [3, 3]
    vector<int> factors10 = factorizer.primeFactors(10); // [2, 5]

    cout << "Prime factors of 9: ";
    for (int f : factors9) cout << f << " ";
    cout << endl;

    cout << "Prime factors of 10: ";
    for (int f : factors10) cout << f << " ";
    cout << endl;

    
    cout << "Is 17 prime? " << (factorizer.isPrime(17) ? "true" : "false") << endl;
    cout << "Is 36 prime? " << (factorizer.isPrime(36) ? "true" : "false") << endl;
    cout << "Is 36 composite? " << (factorizer.isComposite(36) ? "true" : "false") << endl;

    
    cout << "12/26 reduced: " << factorizer.reduce(12, 26) << endl;
    cout << "12/12 reduced: " << factorizer.reduce(12, 12) << endl; 
    cout << "36/12 reduced: " << factorizer.reduce(36, 12) << endl; 
    cout << "12/37 reduced: " << factorizer.reduce(12, 37) << endl; 

    return 0;
}
