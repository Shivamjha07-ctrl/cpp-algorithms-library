// Project Euler #10: Summation of primes below 2,000,000
#include <iostream>
#include <vector>

int main() {
    const int LIMIT = 2000000;
    std::vector<bool> isPrime(LIMIT, true);
    isPrime[0] = isPrime[1] = false;
    long long sum = 0;
    for (int i = 2; i < LIMIT; ++i) {
        if (isPrime[i]) {
            sum += i;
            if (1LL * i * i < LIMIT) {
                for (int j = i * i; j < LIMIT; j += i) isPrime[j] = false;
            }
        }
    }
    std::cout << sum << "\n"; // 142913828922
    return 0;
}
