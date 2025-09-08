#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <string>
#include <cctype>

using namespace std;

// Task 1: Integer vector processing
void processIntegerVector(const string& filename, int n) {
    vector<int> numbers;
    ifstream inFile(filename);
    int num;
    for (int i = 0; i < n && inFile >> num; ++i) {
        numbers.push_back(num);
    }
    inFile.close();

    int third = n / 3;
    sort(numbers.begin(), numbers.begin() + third, greater<int>());
    sort(numbers.begin() + 2 * third, numbers.end(), less<int>());

    auto newEnd = unique(numbers.begin(), numbers.end());
    numbers.erase(newEnd, numbers.end());

    vector<int> lessEqual10, greater10;
    partition_copy(numbers.begin(), numbers.end(),
                   back_inserter(lessEqual10),
                   back_inserter(greater10),
                   [](int x) { return x <= 10; });

    transform(greater10.begin(), greater10.end(), greater10.begin(),
              [](int x) { return x + 100; });

    auto [min_it, max_it] = minmax_element(numbers.begin(), numbers.end());
    int min_val = *min_it, max_val = *max_it;
    replace_if(numbers.begin(), numbers.end(),
               [](int x) { return x > 100; }, max_val);
    replace_if(numbers.begin(), numbers.end(),
               [](int x) { return x < -100; }, min_val);

    numbers.erase(remove_if(numbers.begin(), numbers.end(),
                           [](int x) { return x >= -5 && x <= 5; }),
                  numbers.end());
    
    cout << "Processed numbers: ";
    for (int x : numbers) cout << x << " ";
    cout << endl;
}

// Task 2: String vector processing
void processStringVector(const string& filename) {
    // Read strings from file
    vector<string> names;
    ifstream inFile(filename);
    string name;
    while (getline(inFile, name)) {
        names.push_back(name);
    }
    inFile.close();

    // 1. Count occurrences of names entered from keyboard
    cout << "Enter names to count (empty line to stop):\n";
    while (getline(cin, name) && !name.empty()) {
        int count = count_if(names.begin(), names.end(),
                            [&name](const string& s) { return s == name; });
        cout << "Name '" << name << "' appears " << count << " times\n";
    }

    // 2. Convert to uppercase, then lowercase
    vector<string> names_upper = names;
    for (auto& s : names_upper) {
        transform(s.begin(), s.end(), s.begin(), ::toupper);
    }
    vector<string> names_lower = names;
    for (auto& s : names_lower) {
        transform(s.begin(), s.end(), s.begin(), ::tolower);
    }

    // 3. Reorganize: vowels first, then consonants, preserving relative order
    auto isVowelStart = [](const string& s) {
        if (s.empty()) return false;
        char c = tolower(s[0]);
        return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
    };
    stable_partition(names.begin(), names.end(), isVowelStart);

    // Output results
    cout << "Names (vowels first, then consonants): ";
    for (const auto& s : names) cout << s << " ";
    cout << endl;
}

int main() {
    // Task 1
    int n;
    cout << "Enter number of integers to process (up to 1000): ";
    cin >> n;
    n = min(n, 1000);
    processIntegerVector("numbers.txt", n);

    // Task 2
    processStringVector("names.txt");

    return 0;
}