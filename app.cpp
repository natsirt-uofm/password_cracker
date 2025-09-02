#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Increment a "base-N number" represented as indices
bool increment(vector<int>& indices, int base) {
    for (int i = indices.size() - 1; i >= 0; --i) {
        if (indices[i] + 1 < base) {
            indices[i]++;
            return true;
        } else {
            indices[i] = 0;
        }
    }
    return false; // overflow, finished all combinations
}

int main() {
    string characters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    string target;

    cout << "Enter the password to crack (any length): ";
    cin >> target;

    int base = characters.size();
    int length = target.size();
    vector<int> indices(length, 0); // start with "aaaa..." in indices

    long long attempts = 0;
    while (true) {
        // Convert indices to string
        string attempt = "";
        for (int idx : indices) {
            attempt += characters[idx];
        }

        attempts++;
        if (attempt == target) {
            cout << "Password found: " << attempt << " in " << attempts << " attempts\n";
            break;
        }

        if (!increment(indices, base)) {
            cout << "Password not found after trying all combinations.\n";
            break;
        }

        // Optional: print progress every 1 million tries
        // if (attempts % 1000000 == 0) cout << "Attempts: " << attempts << endl;
    }

    return 0;
}
