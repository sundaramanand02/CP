struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }
    uint64_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM = std::chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }

    template <typename T1, typename T2>
    uint64_t operator()(const std::pair<T1, T2>& p) const {
        // Hash both elements individually using our base integer hash
        uint64_t h1 = (*this)(p.first);
        uint64_t h2 = (*this)(p.second);
        
        // Combine them securely. 
        // A simple XOR isn't great because hash(x, x) would become 0.
        // We shift the second hash to prevent symmetry collisions.
        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2)); 
    }

    // 3. Overload for std::string (Polynomial Rolling Hash)
    uint64_t operator()(const std::string& s) const {
        uint64_t hash_val = 0;
        const uint64_t p = 31; // Prime roughly equal to alphabet size
        const uint64_t m = 1e9 + 9; // Large prime modulus
        uint64_t p_pow = 1;
        
        // Standard rolling hash
        for (char c : s) {
            hash_val = (hash_val + (c - 'a' + 1) * p_pow) % m;
            p_pow = (p_pow * p) % m;
        }
        
        // Pass the resulting integer through our splitmix64 randomizer 
        // to protect against anti-hash string test cases!
        return (*this)(hash_val); 
    }
    
};

template<typename K, typename V>
class DoubleHashMap {
    static const int CAPACITY = 1 << 20; 
    static const K EMPTY_KEY = -1;       
    
    K keys[CAPACITY];
    V values[CAPACITY];
    custom_hash hasher;

    // A simple second hash function to generate the step size
    uint64_t hash2(K key) {
        // Use the same splitmix64 but tweak the input so it's different from hash1
        uint64_t h = hasher(key ^ 0xdeadbeef); 
        return h | 1; // Bitwise OR with 1 ensures the step size is ALWAYS ODD
    }

public:
    DoubleHashMap() {
        for (int i = 0; i < CAPACITY; i++) {
            keys[i] = EMPTY_KEY;
            values[i] = 0;
        }
    }

    int locate(K key) {
        int idx = hasher(key) & (CAPACITY - 1);
        
        if (keys[idx] == EMPTY_KEY || keys[idx] == key) {
            return idx; // Found it on the first try (i = 0)
        }

        // Collision occurred! Calculate our custom step size for this specific key
        int step = hash2(key) & (CAPACITY - 1);
        
        // i is implicitly increasing as we keep adding 'step'
        while (keys[idx] != EMPTY_KEY && keys[idx] != key) {
            idx = (idx + step) & (CAPACITY - 1); 
        }
        
        return idx;
    }

    V& operator[](K key) {
        int idx = locate(key);
        if (keys[idx] == EMPTY_KEY) {
            keys[idx] = key;
        }
        return values[idx];
    }
};