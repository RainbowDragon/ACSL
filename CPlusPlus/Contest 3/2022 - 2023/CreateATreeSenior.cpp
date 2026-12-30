/**
 * ACSL 2022-2023 - Contest 3 - Create a Tree - Senior Division
 */

#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

int find_left_child(const std::vector<int>& values, int idx, int left_bound) {
    const int current_depth = values[static_cast<std::size_t>(idx)];
    const int target = current_depth + 1;
    for (int j = idx - 1; j >= left_bound; --j) {
        if (values[static_cast<std::size_t>(j)] < current_depth) {
            break;
        }
        if (values[static_cast<std::size_t>(j)] == target) {
            return j;
        }
    }
    return -1;
}

int find_right_child(const std::vector<int>& values, int idx, int right_bound) {
    const int current_depth = values[static_cast<std::size_t>(idx)];
    const int target = current_depth + 1;
    for (int j = idx + 1; j <= right_bound; ++j) {
        if (values[static_cast<std::size_t>(j)] < current_depth) {
            break;
        }
        if (values[static_cast<std::size_t>(j)] == target) {
            return j;
        }
    }
    return -1;
}

void traverse(
    const std::vector<char>& letters,
    const std::vector<int>& values,
    int idx,
    int left_bound,
    int right_bound,
    std::string& preorder,
    std::string& postorder
) {
    preorder.push_back(letters[static_cast<std::size_t>(idx)]);

    const int left_child = find_left_child(values, idx, left_bound);
    if (left_child != -1) {
        traverse(letters, values, left_child, left_bound, idx - 1, preorder, postorder);
    }

    const int right_child = find_right_child(values, idx, right_bound);
    if (right_child != -1) {
        traverse(letters, values, right_child, idx + 1, right_bound, preorder, postorder);
    }

    postorder.push_back(letters[static_cast<std::size_t>(idx)]);
}

/*
 * Complete the 'preorder_and_postorder' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts STRING text as parameter.
 */
std::string preorder_and_postorder(const std::string& text) {
    if (text.empty()) {
        return "";
    }

    std::vector<char> letters{text[0]};
    std::vector<int> values{0};

    for (std::size_t i = 1; i < text.size(); ++i) {
        const char ch = text[i];
        const auto it = std::lower_bound(letters.begin(), letters.end(), ch);
        const std::size_t idx = static_cast<std::size_t>(it - letters.begin());

        int depth = 0;
        if (idx == 0) {
            depth = values.front() + 1;
        } else if (idx == letters.size()) {
            depth = values.back() + 1;
        } else {
            depth = std::max(values[idx - 1], values[idx]) + 1;
        }

        letters.insert(letters.begin() + static_cast<std::ptrdiff_t>(idx), ch);
        values.insert(values.begin() + static_cast<std::ptrdiff_t>(idx), depth);
    }

    const auto root_it = std::find(values.begin(), values.end(), 0);
    const int root_idx = static_cast<int>(root_it - values.begin());

    std::string preorder;
    std::string postorder;
    preorder.reserve(text.size());
    postorder.reserve(text.size());

    traverse(letters, values, root_idx, 0, static_cast<int>(letters.size()) - 1, preorder, postorder);

    return preorder + " " + postorder;
}

int main() {
    const std::array<std::string, 10> inputs = {
        "PYTHONN",
        "BINARYSEARCHTREE",
        "CORONAVIRUS",
        "FINALSFORACSL",
        "HACKERRANKPLATFORM",
        "MOTHER",
        "ACSLCONTEST",
        "SUPERCALIFRAGILISTIC",
        "JAVAPROGRAMMING",
        "ABDFHKMOQTVWYZ",
    };

    const std::array<std::string, 10> expected_outputs = {
        "PHONNYT NNOHTYP",
        "BAAIECEEHNRRRYST AAEECHERRTSYRNIB",
        "CAOONIRRVUS AINORSUVROC",
        "FAAFCINLLSORS ACFALLSROSNIF",
        "HAAACEFKKRRNLMPORT AAFECAKMLORPNRTRKH",
        "MHEOTR EHRTOM",
        "ACCSLEONSTT CENSOLTTSCA",
        "SPECAACLIFGIIILRRSUT ACACIIIGFLILERSRPTUS",
        "JAAAGGIVPOMMNRR AAGIGAMNMORRPVJ",
        "ABDFHKMOQTVWYZ ZYWVTQOMKHFDBA",
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        const std::string actual = preorder_and_postorder(inputs[i]);

        if (expected_outputs[i] == actual) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}