#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using ql = __int128_t;

mt19937 rnd(42694269);

// [l, r)
void insertionSort(vector<int>& a, int l, int r) {
    for (int i = l + 1; i < r; ++i) {
        int idx = i;
        int val = a[i];
        for (; idx > l; --idx) {
            if (a[idx - 1] <= val) break;
            a[idx] = a[idx - 1];
        }
        a[idx] = val;
    }
}

void heapify(vector<int>& a, int l, int r, int i) {
    while (l + 2 * (i - l) + 1 < r) {
        int j = l + 2 * (i - l) + 1;
        if (j + 1 < r && a[j + 1] > a[j]) ++j;
        if (a[j] <= a[i]) break;
        swap(a[j], a[i]);
        i = j;
    }
}

void buildMaxHeap(vector<int>& a, int l, int r) {
    for (int i = (r - l) / 2 - 1; i >= 0; --i) {
        heapify(a, l, r, l + i);
    }
}

void heapSort(vector<int>& a, int l, int r) {
    buildMaxHeap(a, l, r);
    while (r - l > 0) {
        swap(a[l], a[r - 1]);
        --r;
        heapify(a, l, r, l);
    }
}

void introSort(vector<int>& a, int l, int r, int depth_limit) {
    if (r - l <= 16) {
        insertionSort(a, l, r);
        return;
    }
    if (depth_limit == 0) {
        heapSort(a, l, r);
        return;
    }

    int idx = l + (rnd() % (r - l));
    int pivot = a[idx];

    int left = l;
    int right = r - 1;
    while (left < right) {
        while (a[left] < pivot) {
            ++left;
        }
        while (a[right] > pivot) {
            --right;
        }

        if (left <= right) {
            swap(a[left++], a[right--]);
        }
    }

    if (l < right + 1) {
        introSort(a, l, right + 1, depth_limit - 1);
    }
    if (left < r) {
        introSort(a, left, r, depth_limit - 1);
    }
}

void sort(vector<int>& a) {
    int n = (int)a.size();
    int depth_limit = 2 * (31 - __builtin_clz(n));
    introSort(a, 0, n, depth_limit);
}

void default_quick_sort(vector<int>& a, int l, int r) {
    if (l + 1 == r) return;

    int idx = l + (rnd() % (r - l));
    int pivot = a[idx];

    int left = l;
    int right = r - 1;
    while (left < right) {
        while (a[left] < pivot) {
            ++left;
        }
        while (a[right] > pivot) {
            --right;
        }

        if (left <= right) {
            swap(a[left++], a[right--]);
        }
    }

    if (l < right + 1) {
        default_quick_sort(a, l, right + 1);
    }
    if (left < r) {
        default_quick_sort(a, left, r);
    }
}

class ArrayGenerator {
    mt19937 rnd;

public:
    explicit ArrayGenerator(int seed) : rnd(seed) {}

    vector<int> GetRandom(size_t n, int min, int max) {
        vector<int> res(n);
        std::uniform_int_distribution<int> distribution(min, max);
        for (size_t i = 0; i < n; ++i) {
            res[i] = distribution(rnd);
        }
        return res;
    }

    vector<int> GetSorted(size_t n, bool descending = false) {
        vector<int> res(n);
        iota(res.begin(), res.end(), 0);

        if (descending) {
            reverse(res.begin(), res.end());
        }
        return res;
    }

    vector<int> GetAlmostSorted(size_t n, int swaps_count) {
        vector<int> res = GetSorted(n, false);

        for (int i = 0; i < swaps_count; ++i) {
            size_t idx1 = rnd() % n;
            size_t idx2 = rnd() % n;
            swap(res[idx1], res[idx2]);
        }
        return res;
    }
};

class SortTester {
    ArrayGenerator& generator;

public:
    explicit SortTester(ArrayGenerator& gen) : generator(gen) {}

    void RunTest(
        const string& sort_type,
        const string& data_type,
        size_t min_size,
        size_t max_size,
        size_t step,
        int runs_per_size,
        const string& output_filename)
    {
        ofstream outFile(output_filename);

        outFile << "N,AverageTime_ms" << endl;

        for (size_t currentSize = min_size; currentSize <= max_size; currentSize += step) {

            vector<ll> durations;
            vector<int> src;
            if (data_type == "random") {
                src = generator.GetRandom(currentSize, 0, 10000);
            } else if (data_type == "reversed") {
                src = generator.GetSorted(currentSize, true);
            } else {
                src = generator.GetAlmostSorted(currentSize, currentSize / 100);
            }

            for (int i = 0; i < runs_per_size; ++i) {
                auto data = src;

                auto start = std::chrono::high_resolution_clock::now();

                if (sort_type == "standard") {
                    default_quick_sort(data, 0, currentSize);
                } else if (sort_type == "hybrid") {
                    sort(data);
                }

                auto elapsed = std::chrono::high_resolution_clock::now() - start;
                long long msec = std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count();
                durations.push_back(msec);
            }

            ll sum = accumulate(durations.begin(), durations.end(), 0LL);
            ll average_ms = sum / runs_per_size;

            outFile << currentSize << "," << average_ms << endl;
            cout << currentSize << " done!" << endl;
        }

        outFile.close();
    }
};

void solve() {
    ArrayGenerator generator(69426942);
    SortTester tester(generator);

    const size_t MAX_SIZE = 100'000;
    const size_t STEP = 100;
    const size_t MIN_SIZE = 500;
    const int RUNS = 5;

    tester.RunTest("standard", "random", MIN_SIZE, MAX_SIZE, STEP, RUNS, "standard_random.csv");
    tester.RunTest("standard", "reversed", MIN_SIZE, MAX_SIZE, STEP, RUNS, "standard_reversed.csv");
    tester.RunTest("standard", "almost_sorted", MIN_SIZE, MAX_SIZE, STEP, RUNS, "standard_almost_sorted.csv");
    tester.RunTest("hybrid", "random", MIN_SIZE, MAX_SIZE, STEP, RUNS, "introsort_random.csv");
    tester.RunTest("hybrid", "reversed", MIN_SIZE, MAX_SIZE, STEP, RUNS, "introsort_reversed.csv");
    tester.RunTest("hybrid", "almost_sorted", MIN_SIZE, MAX_SIZE, STEP, RUNS, "introsort_almost_sorted.csv");
}

signed main() {
#ifdef DarkReck
    //freopen("..\\input.txt", "r", stdin);
    //freopen("..\\output.txt", "w", stdout);
#endif
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    solve();
}