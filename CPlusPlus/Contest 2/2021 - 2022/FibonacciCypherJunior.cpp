/**
 * ACSL 2021-2022 - Contest 2 - Fibonacci Cypher - Junior Division
 */

#include <array>
#include <cstddef>
#include <iostream>
#include <string>

/*
 * Complete the 'fib_cypher' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. CHARACTER key
 *  2. STRING msg
 */
std::string fib_cypher(char key, const std::string& msg) {
    int key_offset = key - 'a';
    int fib_prev = 1;
    int fib_curr = 2;
    std::string result;

    for (std::size_t i = 0; i < msg.size(); ++i) {
        int offset = (fib_prev + key_offset) % 26 + 'a';
        int encoded = offset + static_cast<unsigned char>(msg[i]);
        if (i > 0) {
            result.push_back(' ');
        }
        result += std::to_string(encoded);

        int next = (fib_prev + fib_curr) % 26;
        fib_prev = fib_curr;
        fib_curr = next;
    }

    return result;
}

int main() {
    struct TestCase {
        char key;
        std::string msg;
        std::string expected;
    };

    const std::array<TestCase, 10> test_cases = {{
        {'h', "ACSL c2", "170 173 190 185 144 216 149"},
        {
            's',
            "Python Programming",
            "196 238 234 224 208 212 142 177 232 211 206 228 199 210 223 205 209 213",
        },
        {
            'a',
            "Fibonacci Numbers",
            "168 204 198 213 215 207 217 204 205 140 189 239 219 207 223 222 222",
        },
        {'j', "Help ME!", "179 209 217 223 146 196 170 147"},
        {
            'z',
            "It is 9:30 in the morning.",
            "170 214 131 206 219 141 174 162 150 155 142 226 219 140 237 211 207 149 210 233 215 211 211 221 224 156",
        },
        {
            'h',
            "ACSL Contest 2",
            "170 173 190 185 144 184 210 222 223 216 233 219 149 166",
        },
        {
            'b',
            "Madam, I'm Adam!",
            "176 197 201 200 215 155 151 179 140 218 144 162 211 207 206 142",
        },
        {
            'a',
            "Java programs are the best.",
            "172 196 218 199 137 222 232 216 203 222 208 231 225 141 219 222 208 150 218 201 203 134 205 213 237 227 156",
        },
        {
            'd',
            "What are we really doing?",
            "188 206 200 221 140 210 235 209 135 230 215 131 227 213 196 219 218 242 137 200 216 210 220 218 162",
        },
        {
            'g',
            "This is the Fibonacci Cypher!",
            "188 209 211 223 143 221 213 143 222 218 218 134 186 220 200 225 223 195 207 202 213 140 180 239 214 221 217 218 150",
        },
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        std::string result = fib_cypher(tc.key, tc.msg);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}