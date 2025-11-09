#include <iostream>
#include <iomanip>   // for setprecision
#include <algorithm> // for std::max and std::min
using namespace std;

// -----------------------------
// Membership function for "Cold"
// Type     : Left Shoulder
// -----------------------------
float coldMembership(float temp) {
    if (temp <= 10) return 1.0;
    else if (temp >= 20) return 0.0;
    else return (20 - temp) / 10.0;
}

// -----------------------------
// Membership function for "Warm"
// Type     : Triangular
// -----------------------------
float warmMembership(float temp) {
    if (temp <= 10 || temp >= 30) return 0.0;
    else if (temp == 20) return 1.0;
    else if (temp > 10 && temp < 20)
        return (temp - 10) / 10.0;
    else
        return (30 - temp) / 10.0;
}

// -----------------------------
// Membership function for "Hot"
// Type     : Right Shoulder
// -----------------------------
float hotMembership(float temp) {
    if (temp <= 25) return 0.0;
    else if (temp >= 35) return 1.0;
    else return (temp - 25) / 10.0;
}

int main() {
    float temperature;

    // Ask user for temperature
    cout << "Enter temperature in Celsius: ";
    cin >> temperature;

    // Step 1: Membership values
    float cold = coldMembership(temperature);
    float warm = warmMembership(temperature);
    float hot  = hotMembership(temperature);

    // Step 2: Fuzzy Operations
    float unionCW = max(cold, warm);          // Union
    float interCW = min(cold, warm);          // Intersection
    float compCold = 1 - cold;                // Complement (NOT)
    float algebraicSum = min(1.0f, cold + warm - (cold * warm)); // Algebraic Sum
    float algebraicProduct = cold * warm;     // Algebraic Product
    float boundedSum = min(1.0f, cold + warm);                    // Bounded Sum
    float boundedDiff = max(0.0f, cold + warm - 1.0f);            // Bounded Difference

    // Step 3: Display Results
    cout << fixed << setprecision(2);
    cout << "\n==============================\n";
    cout << "Temperature: " << temperature << "°C\n";
    cout << "==============================\n";
    cout << "Fuzzy Memberships:\n";
    cout << "Cold : " << cold << endl;
    cout << "Warm : " << warm << endl;
    cout << "Hot  : " << hot << endl;

    cout << "\nFuzzy Operations:\n";
    cout << "Cold ∪ Warm (Union)             : " << unionCW << endl;
    cout << "Cold ∩ Warm (Intersection)      : " << interCW << endl;
    cout << "¬Cold (Complement)              : " << compCold << endl;
    cout << "Algebraic Sum (Cold ⊕ Warm)     : " << algebraicSum << endl;
    cout << "Algebraic Product (Cold ⊗ Warm) : " << algebraicProduct << endl;
    cout << "Bounded Sum                     : " << boundedSum << endl;
    cout << "Bounded Difference              : " << boundedDiff << endl;

    return 0;
}
