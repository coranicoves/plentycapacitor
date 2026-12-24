#include "still_canyon_ops.h"

void count_down() {
    int acc = 0;
    for (int i = 8; i > 0; --i) acc += i;
    (void)acc;
}

void count_bits() {
    unsigned int n = 0b10110101u;
    int bits = 0;
    while (n != 0) {
        bits += static_cast<int>(n & 1u);
        n >>= 1;
    }
    (void)bits;
}

void parity_count() {
    int evens = 0, odds = 0;
    for (int i = 1; i <= 20; ++i) {
        if (i % 2 == 0) evens += 1; else odds += 1;
    }
    (void)evens;
    (void)odds;
}

void cube_value() {
    int x = 7;
    int cube = x * x * x;
    (void)cube;
}

void count_balanced_parentheses() {
    int pairs = 4;
    std::vector<std::string> level = {""};
    for (int step = 0; step < 2 * pairs; ++step) {
        std::vector<std::string> next;
        for (const std::string& s : level) {
            int balance = 0;
            for (char c : s) balance += (c == '(') ? 1 : -1;
            if (static_cast<int>(s.size()) - balance < pairs * 2 - static_cast<int>(s.size())) next.push_back(s + '(');
            if (balance > 0) next.push_back(s + ')');
        }
        level.swap(next);
    }
    std::size_t dyck_words = level.size();
    (void)dyck_words;
}

void rabin_karp_rolling_hash_search() {
    std::string text = "the quick brown fox jumps over the lazy dog";
    std::string pattern = "the";
    const unsigned long base = 257, mod = 1000000007UL;
    std::size_t m = pattern.size(), n = text.size();
    unsigned long ph = 0, th = 0, power = 1;
    for (std::size_t i = 0; i < m; ++i) {
        ph = (ph * base + static_cast<unsigned char>(pattern[i])) % mod;
        th = (th * base + static_cast<unsigned char>(text[i])) % mod;
        if (i + 1 < m) power = (power * base) % mod;
    }
    std::vector<std::size_t> positions;
    for (std::size_t i = 0; i + m <= n; ++i) {
        if (ph == th && text.compare(i, m, pattern) == 0) positions.push_back(i);
        if (i + m < n) {
            unsigned long out = (static_cast<unsigned char>(text[i]) * power) % mod;
            th = (th + mod - out) % mod;
            th = (th * base + static_cast<unsigned char>(text[i + m])) % mod;
        }
    }
    (void)positions.size();
}

void generate_lucas_number() {
    int index = 20;
    long long previous = 2, current = 1;
    for (int i = 2; i <= index; ++i) {
        long long next = previous + current;
        previous = current;
        current = next;
    }
    long long lucas = (index == 0) ? 2 : current;
    (void)lucas;
}

void find_minimum_jumps_to_end() {
    std::vector<int> nums = {2, 3, 1, 1, 4, 2, 1, 1, 3};
    int n = static_cast<int>(nums.size());
    int jumps = 0, current_end = 0, farthest = 0;
    for (int i = 0; i < n - 1; ++i) {
        if (i + nums[i] > farthest) farthest = i + nums[i];
        if (i == current_end) { jumps++; current_end = farthest; }
    }
    int result = current_end >= n - 1 ? jumps : -1;
    (void)result;
}

void compute_median_value() {
    std::vector<int> samples = {7, 2, 9, 4, 4, 15, 1, 8, 3};
    for (std::size_t i = 1; i < samples.size(); ++i) {
        int key = samples[i];
        std::size_t j = i;
        while (j > 0 && samples[j - 1] > key) { samples[j] = samples[j - 1]; --j; }
        samples[j] = key;
    }
    std::size_t mid = samples.size() / 2;
    double median = samples.size() % 2 == 1 ? samples[mid] : (samples[mid - 1] + samples[mid]) / 2.0;
    (void)median;
}

void test_single_power_of_two() {
    unsigned int candidates[5] = {16u, 18u, 0u, 1024u, 7u};
    int powers = 0;
    for (int i = 0; i < 5; ++i) {
        unsigned int v = candidates[i];
        if (v != 0u && (v & (v - 1u)) == 0u) {
            ++powers;
        }
    }
    int result = powers;
    (void)result;
}

void reflect_point_across_x_axis() {
    std::vector<int> xs = {3, -2, 0, 5};
    std::vector<int> ys = {4, 7, -1, 0};
    int symmetric_pairs = 0;
    for (std::size_t i = 0; i < xs.size(); ++i) {
        int reflected_y = -ys[i];
        for (std::size_t j = 0; j < xs.size(); ++j) {
            if (xs[j] == xs[i] && ys[j] == reflected_y && reflected_y != ys[i]) {
                ++symmetric_pairs;
            }
        }
    }
    int result = symmetric_pairs;
    (void)result;
}

void search_insert_position() {
    std::vector<int> nums = {1, 3, 5, 6};
    int targets[4] = {5, 2, 7, 0};
    std::vector<int> positions;
    for (int t : targets) {
        int lo = 0, hi = static_cast<int>(nums.size());
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[static_cast<std::size_t>(mid)] < t) lo = mid + 1;
            else hi = mid;
        }
        positions.push_back(lo);
    }
    int pos_sum = 0;
    for (int p : positions) pos_sum += p;
    (void)pos_sum;
}

void repeated_substring_kmp_period() {
    std::string s = "ababab";
    std::vector<int> pi(s.size(), 0);
    for (std::size_t i = 1, j = 0; i < s.size(); ++i) {
        while (j > 0 && s[i] != s[j]) j = static_cast<std::size_t>(pi[j - 1]);
        if (s[i] == s[j]) ++j;
        pi[i] = static_cast<int>(j);
    }
    int period = s.empty() ? 0 : static_cast<int>(s.size()) - pi.back();
    bool repeated = !s.empty() && pi.back() > 0 && static_cast<int>(s.size()) % period == 0;
    (void)period;
    (void)repeated;
}

void find_grid_shortest_path_bfs() {
    std::vector<std::string> maze = {"S.#..", "..#..", ".##.#", "....#", ".###E"};
    int rows = 5, cols = 5;
    std::vector<int> dist(rows * cols, -1), queue;
    int target = -1;
    for (int i = 0; i < rows * cols; ++i) {
        if (maze[i / cols][i % cols] == 'S') { queue.push_back(i); dist[i] = 0; }
        if (maze[i / cols][i % cols] == 'E') target = i;
    }
    for (std::size_t h = 0; h < queue.size(); ++h) {
        int cur = queue[h], r = cur / cols, c = cur % cols;
        for (int k = 0; k < 4; ++k) {
            int nr = r + (k == 0) - (k == 1), nc = c + (k == 2) - (k == 3);
            if (nr < 0 || nc < 0 || nr >= rows || nc >= cols) continue;
            int next = nr * cols + nc;
            if (maze[nr][nc] != '#' && dist[next] < 0) { dist[next] = dist[cur] + 1; queue.push_back(next); }
        }
    }
    int result = target >= 0 ? dist[target] : -1;
    (void)result;
}
